// Copyright (c) 2026 MrChest
// Licensed under the MIT License
/// @file
/// @brief Interactive input loop and slash command parsing.
#ifndef REPL_H
#define REPL_H

#include <string>

namespace Oblivia
{
/// Interactive commands recognized before tokenization.
enum class Command
{
    Null,
    Exit,
    Help,
    LiseVariables,
    ScopeUp,
    ScopeDown,
    Scope
};
/// Map an exact command spelling to its tag, or Command::Null for ordinary input.
Command toCommand(const std::string &a);
/// Read complete lines until EOF or the exit command, preserving bindings between lines.
void REPL();
/// Check whether the entire input is a supported slash command.
bool isCommand(const std::string &a);
} // namespace Oblivia

#endif
