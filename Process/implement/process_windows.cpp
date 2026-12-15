// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#define NOMINMAX
#include "../process.h"
#include <algorithm>
#include <system_error>
#include <thread>
#include <windows.h>

namespace Oblivia
{
namespace
{
struct Handle
{
    HANDLE value = nullptr;
    void close()
    {
        if (value)
            CloseHandle(value);
        value = nullptr;
    }
    ~Handle()
    {
        close();
    }
};

struct Pipe
{
    Handle reader, writer;
    bool open(bool input)
    {
        SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
        return CreatePipe(&reader.value, &writer.value, &security, 0) &&
               SetHandleInformation(input ? writer.value : reader.value, HANDLE_FLAG_INHERIT, 0);
    }
};
bool wide(const std::string &text, std::wstring &out)
{
    int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.c_str(), -1, nullptr, 0);
    if (!size)
        return false;
    out.resize(size);
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.c_str(), -1, out.data(), size))
        return false;
    out.pop_back();
    return true;
}

std::wstring quote(const std::wstring &text)
{
    std::wstring arg(1, L'"');
    size_t slashes = 0;
    for (auto c : text)
    {
        if (c == L'\\')
        {
            ++slashes;
            continue;
        }
        arg.append(c == L'"' ? 2 * slashes + 1 : slashes, L'\\');
        arg.push_back(c);
        slashes = 0;
    }
    arg.append(2 * slashes, L'\\');
    arg.push_back(L'"');
    return arg;
}

DWORD readStream(Handle &reader, std::string &text)
{
    char buffer[16384];
    DWORD n;
    while (ReadFile(reader.value, buffer, sizeof buffer, &n, nullptr))
    {
        if (!n)
            return ERROR_SUCCESS;
        text.append(buffer, n);
    }
    DWORD error = GetLastError();
    reader.close();
    return error == ERROR_BROKEN_PIPE ? ERROR_SUCCESS : error;
}

DWORD writeStream(Handle &writer, const std::string &text)
{
    DWORD error = 0;
    for (size_t pos = 0; pos < text.size();)
    {
        DWORD n = 0;
        if (!WriteFile(writer.value, text.data() + pos, static_cast<DWORD>(std::min<size_t>(16384, text.size() - pos)),
                       &n, nullptr))
        {
            error = GetLastError();
            break;
        }
        if (!n)
        {
            error = ERROR_WRITE_FAULT;
            break;
        }
        pos += n;
    }
    writer.close();
    return error;
}
} // namespace
Situation runProcess(const std::string &path, const std::vector<std::string> &args, const std::string &input,
                     ProcessResult &result)
{
    auto fail = [&](DWORD code) {
        result.diagnostic = "Windows error " + std::to_string(code);
        return Situation::BadFunctionCall;
    };
    std::wstring program;
    if (!wide(path, program))
        return fail(GetLastError());
    if (program.empty() || program.find(L'"') != std::wstring::npos)
        return fail(ERROR_INVALID_NAME);
    std::wstring command = quote(program);
    for (auto &arg : args)
    {
        std::wstring text;
        if (!wide(arg, text))
            return fail(GetLastError());
        command += L" " + quote(text);
    }
    Pipe in, out, err;
    if (!in.open(true) || !out.open(false) || !err.open(false))
        return fail(GetLastError());
    STARTUPINFOEXW startup{};
    startup.StartupInfo.cb = sizeof startup;
    startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    startup.StartupInfo.hStdInput = in.reader.value;
    startup.StartupInfo.hStdOutput = out.writer.value;
    startup.StartupInfo.hStdError = err.writer.value;
    HANDLE inherited[] = {in.reader.value, out.writer.value, err.writer.value};
    SIZE_T size = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
    std::vector<unsigned char> buffer(size);
    startup.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(buffer.data());
    if (!InitializeProcThreadAttributeList(startup.lpAttributeList, 1, 0, &size))
        return fail(GetLastError());
    PROCESS_INFORMATION info{};
    BOOL created = UpdateProcThreadAttribute(startup.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherited,
                                             sizeof inherited, nullptr, nullptr) &&
                   CreateProcessW(nullptr, command.data(), nullptr, nullptr, TRUE, EXTENDED_STARTUPINFO_PRESENT,
                                  nullptr, nullptr, &startup.StartupInfo, &info);
    DWORD error = created ? 0 : GetLastError();
    DeleteProcThreadAttributeList(startup.lpAttributeList);
    if (!created)
        return fail(error);
    Handle process{info.hProcess};
    CloseHandle(info.hThread);
    in.reader.close();
    out.writer.close();
    err.writer.close();
    DWORD writeError = 0, readError = 0;
    std::thread writer, reader;
    try
    {
        writer = std::thread([&] { writeError = writeStream(in.writer, input); });
        reader = std::thread([&] { readError = readStream(err.reader, result.error); });
        error = readStream(out.reader, result.output);
    }
    catch (const std::system_error &)
    {
        error = ERROR_NOT_ENOUGH_MEMORY;
        TerminateProcess(process.value, 1);
    }
    if (writer.joinable())
        writer.join();
    if (reader.joinable())
        reader.join();
    DWORD code;
    if (WaitForSingleObject(process.value, INFINITE) != WAIT_OBJECT_0 || !GetExitCodeProcess(process.value, &code))
        return fail(GetLastError());
    result.exitCode = code;
    if (error || writeError || readError)
        return fail(error ? error : writeError ? writeError : readError);
    return Situation::Success;
}
} // namespace Oblivia
#endif
