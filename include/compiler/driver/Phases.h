#pragma once

#include <compiler/ast/TranslationUnit.h>
#include <compiler/common/diagnostics/SourceLocation.h>
#include <compiler/driver/ExitCode.h>
#include <compiler/driver/Session.h>
#include <compiler/frontend/lexer/TokenSource.h>
#include <compiler/ir/IR.h>

#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

// The phases, in the order in which a file goes through them. Each group has its file in
// src/driver/phases/, which calls the modules that do the work. A phase that fails has already
// said why.
namespace cpp20::compiler::driver {

// Preprocess.cpp

// The tokens of a file, for the parser. `file` has to be in the sources of the session.
std::unique_ptr<frontend::TokenSource> openUnit(Session& session, diagnostics::FileId file);
// Writes the text of a file after preprocessing it (-E).
ExitCode preprocess(Session& session, diagnostics::FileId file);

// Analyze.cpp

// The tree of a program, with its types. Null if the program has errors.
std::unique_ptr<ast::TranslationUnit> analyze(frontend::TokenSource& tokens, Session& session);

// Generate.cpp

// Nothing if the program has something that cannot be translated yet.
std::optional<ir::IRModule> lower(const ast::TranslationUnit& unit, Session& session);
// Translates a correct program and writes what the command asks for: the IR, the object file or
// the program.
ExitCode generate(const ast::TranslationUnit& unit, Session& session);

// Link.cpp

// Makes a program (.exe) from the bytes of an object file.
ExitCode link(const std::vector<std::uint8_t>& object, Session& session);

}  // namespace cpp20::compiler::driver
