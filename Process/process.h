// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Synchronous child process execution and byte streams.
#ifndef PROCESS_H
#define PROCESS_H
#include "../Situation/situation.h"
#include <string>
#include <vector>

namespace Oblivia
{
/// Independent byte streams and termination details for one invocation.
struct ProcessResult
{
    std::string output;     ///< Raw standard output bytes.
    std::string error;      ///< Raw standard error bytes.
    std::string diagnostic; ///< Launch, communication or abnormal termination details.
    /// Program exit status, initially minus one.
    long long exitCode = -1;
};
/// Launch the program directly, drain both output streams and wait for termination.
/// @param path Executable path or program name to look up.
/// @param args Startup arguments excluding the executable name.
/// @param input Bytes written to stdin before closing the pipe.
/// @param[out] result Fresh result object receiving streams and termination information.
/// @return Success for completed communication. Check exitCode separately for program failure.
Situation runProcess(const std::string &path, const std::vector<std::string> &args, const std::string &input,
                     ProcessResult &result);
} // namespace Oblivia
#endif
