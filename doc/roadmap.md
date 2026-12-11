# Roadmap

This document outlines the planned features and milestones for the Koji programming language.

---

## Short-term

-   [x] Define the core syntax
-   [x] Implement the basic type system (primitive and custom types)
-   [x] Built-in functions: `print()`, `input()`
-   [x] String interpolation
-   [x] `for` loop with `range()`
-   [x] Organize and write the initial documentation

---

## Mid-term

-   [x] Type-safe standard library
-   [x] Control flow: `if`, `match`, `while`, `break`, `continue`
-   [x] Methods on custom types (`Type.method()`)
-   [x] Error handling model: `Result`, the `?` operator and panics (no `try` / `catch`)
-   [x] Module system with mandatory `export`
-   [x] Value semantics with copy-on-write, move-only types and `drop`
-   [x] User-defined generics, with `equatable` and `orderable` constraints
-   [x] A compiler targeting native binaries (`kojic build`)
-   [x] A self-hosted compiler, written in Koji, with its runtime written in Koji too

---

## Long-term

-   [x] Package manager: packages are repositories of git, versions are tags, chosen by MVS (`koji.mod`, `koji.sum`)
-   [x] Built-in testing framework (`test` blocks, `assert`, `kojic test`)
-   [x] Concurrency: lightweight tasks in groups, channels and shared values (`task`)
-   [x] An HTTP server (`http.serve`), each connection in a task
-   [x] Tasks over several threads, with atomic counts of references only for the values that tasks share
-   [x] The C library only where the system asks for it: none on Linux (static executables), Win32 only on Windows, the thin functions of `libSystem` on macOS (see "The C library only where the system asks for it" in [internals.md](internals.md))
-   [x] A parser of the command line (`cli`), with the help made from the declarations
-   [x] Foreign functions: `foreign` blocks with safe types and handles
-   [x] Generating machine code without a C compiler (Linux on x86-64 and arm64, macOS on arm64 and x86-64, Windows on x86-64: the code, the runtime library and the linking, each tested in CI on its own system; the C backend retired)
-   [x] Koji alone builds and tests Koji: the test suite and the generators of the tables of the library are written in Koji (no Rust, no C compiler)
-   [ ] A playground on the web (`koji-playground`): programs compiled and run on a server, each isolated, as the playgrounds of Rust and Go do
-   [x] Editor support: a language server (`kojic lsp`), a TextMate grammar, and an extension of VS Code on the Marketplace and Open VSX
-   [ ] Lines of Koji in debuggers and profilers: debugging information (DWARF) in the executables of Linux and macOS, so that gdb, lldb and perf show the functions, lines and variables of the source
-   [ ] Benchmarks of the generated code in `bench/`, each against the same program in C (gcc -O2), with Koji within 1.2 times their time (the programs and `bench/run.sh` are there; Koji is at 1.4 to 7 times)

---

This roadmap is a living document and will evolve as the language and its community grow.
