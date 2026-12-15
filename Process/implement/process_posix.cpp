// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#ifndef _WIN32
#include "../process.h"
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <system_error>
#include <thread>
#include <unistd.h>
extern char **environ;
namespace Oblivia
{
namespace
{
struct Pipe
{
    int fd[2] = {-1, -1};
    bool open()
    {
        if (pipe(fd) < 0)
            return false;
        for (auto &end : fd)
        {
            if (end <= STDERR_FILENO)
            {
                int replacement = fcntl(end, F_DUPFD, 3);
                if (replacement < 0)
                    return false;
                close(end);
                end = replacement;
            }
            if (fcntl(end, F_SETFD, FD_CLOEXEC) < 0)
                return false;
        }
        return true;
    }
    void release(int i)
    {
        if (fd[i] >= 0)
        {
            close(fd[i]);
            fd[i] = -1;
        }
    }
    ~Pipe()
    {
        release(0);
        release(1);
    }
};
int readStream(Pipe &stream, std::string &data)
{
    char buffer[16384];
    int error = 0;
    while (true)
    {
        auto n = read(stream.fd[0], buffer, sizeof buffer);
        if (n > 0)
            data.append(buffer, n);
        else if (n == 0)
            break;
        else if (errno != EINTR)
        {
            error = errno;
            break;
        }
    }
    stream.release(0);
    return error;
}

int writeStream(Pipe &stream, const std::string &data)
{
    // Block SIGPIPE only in this short-lived thread, never in the child.
    sigset_t signals;
    sigemptyset(&signals);
    sigaddset(&signals, SIGPIPE);
    int error = pthread_sigmask(SIG_BLOCK, &signals, nullptr);
    size_t offset = 0;
    while (!error && offset < data.size())
    {
        auto n = write(stream.fd[1], data.data() + offset, data.size() - offset);
        if (n > 0)
            offset += n;
        else if (n == 0)
            error = EIO;
        else if (errno != EINTR)
            error = errno;
    }
    stream.release(1);
    return error;
}
} // namespace
Situation runProcess(const std::string &path, const std::vector<std::string> &args, const std::string &input,
                     ProcessResult &result)
{
    auto fail = [&](int error) {
        result.diagnostic = strerror(error);
        return Situation::BadFunctionCall;
    };
    Pipe in, out, err;
    if (!in.open() || !out.open() || !err.open())
        return fail(errno);
    std::vector<char *> argv{const_cast<char *>(path.c_str())};
    for (auto &arg : args)
        argv.push_back(const_cast<char *>(arg.c_str()));
    argv.push_back(nullptr);
    posix_spawn_file_actions_t actions;
    int error = posix_spawn_file_actions_init(&actions);
    if (error)
        return fail(error);
    error = posix_spawn_file_actions_adddup2(&actions, in.fd[0], STDIN_FILENO);
    if (!error)
        error = posix_spawn_file_actions_adddup2(&actions, out.fd[1], STDOUT_FILENO);
    if (!error)
        error = posix_spawn_file_actions_adddup2(&actions, err.fd[1], STDERR_FILENO);
    pid_t pid;
    if (!error)
        error = posix_spawnp(&pid, path.c_str(), &actions, nullptr, argv.data(), environ);
    posix_spawn_file_actions_destroy(&actions);
    if (error)
        return fail(error);
    in.release(0);
    out.release(1);
    err.release(1);
    int writeError = 0, readError = 0;
    std::thread writer, reader;
    try
    {
        writer = std::thread([&] { writeError = writeStream(in, input); });
        reader = std::thread([&] { readError = readStream(err, result.error); });
        error = readStream(out, result.output);
    }
    catch (const std::system_error &e)
    {
        error = e.code().value();
        kill(pid, SIGKILL);
    }
    if (writer.joinable())
        writer.join();
    if (reader.joinable())
        reader.join();
    int status;
    while (waitpid(pid, &status, 0) < 0)
        if (errno != EINTR)
            return fail(errno);
    if (WIFEXITED(status))
        result.exitCode = WEXITSTATUS(status);
    else if (WIFSIGNALED(status))
        result.diagnostic = "Terminated by signal " + std::to_string(WTERMSIG(status));
    if (error || readError || writeError)
        return fail(error ? error : readError ? readError : writeError);
    return Situation::Success;
}
} // namespace Oblivia
#endif
