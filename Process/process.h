// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#ifndef PROCESS_H
#define PROCESS_H
#include "../Situation/situation.h"
#include <string>
#include <vector>

namespace Oblivia
{
struct ProcessResult
{
    std::string output, error, diagnostic;
    long long exitCode = -1;
};
Situation runProcess(const std::string &path, const std::vector<std::string> &args, const std::string &input,
                     ProcessResult &result);
} // namespace Oblivia
#endif
