// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief File-mode interpreter entry point.
#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <string>

namespace Oblivia
{
/// Read one complete statement from path and report diagnostics to stdout.
void interpreter(const std::string &path);
} // namespace Oblivia

#endif
