# Changelog

## 0.9.0 (preview)

### Added

-   `kojic fmt -` writes the standard input on the standard output in the style of Koji (and `kojic fmt --check -` only fails when it is not in it), for editors and tools that hold the text, as the Compiler Explorer does.

## 0.8.0 (preview)

### Added

-   The executables and objects of Linux tell debuggers, profilers and disassemblers the lines of the source of their code (DWARF): gdb stops at a line of Koji and steps line by line; addr2line and `objdump -l` show the lines of the code. The lines change no code: the compiler is the same, byte for byte, with them and without them (`KOJI_LINES=off`).

### Changed

-   In the symbols of an executable or an object, for debuggers, profilers and disassemblers, the top-level code of a program is `top-level code`, no longer a second `main` beside C's entry; the entry of an executable that Koji links itself is `_start`, which it lacked.

## 0.7.0 (preview)

### Changed

-   Koji takes 0.55 to 1.2 times Rust's time on four of the benchmarks (`bench/run.sh`) and 1.5 on n-body, where Rust checks no float.
-   A function, a method, a type or a variable of the top level that its module neither uses nor exports is an error, as an unread local variable and an unused import are: code that compiles has nothing left over. A function used only by itself, or by declarations that are not used either (as two functions that only call each other), is not used; a move-only value held until the end is; so are `drop` and `display`, which the compiler calls. The compiler and the library lost the 15 such declarations they had.

### Fixed

-   On macOS, a connection (`net.connect`, `http.get`...) no longer comes back before it is made, which made its first write fail with "Socket is not connected": it waits until the socket has its peer.
-   On Windows, a program with tasks no longer dies now and then, with no message, when one of them starts a process or calls deep into the system: the stack of the program is committed whole when the tasks start, because Windows grows a stack page by page only for its own thread and the program goes on on any thread of tasks.
-   A task is no longer preempted while it holds a lock of the runtime: one preempted in the lock of an `exclusive` block left the tasks that wanted it spinning on every thread; the program never ended (on one thread, most of the time).
-   An operation on floats whose result is never read checks it again: `mut s = x * y` overflowing, then `s = z`, panics, as an `int` does (the checks of one line made one counted a result read nowhere as covered).

### Faster

-   A loop whose rounds make the same operations on floats (the pairs of bodies of n-body) runs two rounds as one where it can, each operation on both values at once in the registers of two floats; its stores wait for the end of the two; where one would panic or take a slow path the loop runs the round alone as before: n-body 14% fewer instructions, 10% faster.
-   An item read or set at an index of `range(list.length())` (or of a range that starts at 0 or above and ends at the length) checks no bounds while nothing changes the length of the list: n-body 13% fewer instructions.
-   The compiler finds what is live in each function once instead of three times: building the compiler takes 19% fewer instructions.
-   Small functions of other files and of the standard library are inlined too (the messages of their panics still name their files and lines); a `Result` or an `Option` an inlined function returns is not made when the `match` after the call takes it apart: `math.sqrt` of a float is the instruction of the processor, with no record allocated (n-body 12% fewer instructions).
-   The register allocator sees the holes in the life of a value (where it is dead between two uses, as across the other branch of an `if`): another value can take its register meanwhile. N-body 7% fewer instructions, with 39 accesses of the stack in its main loop instead of 96.
-   On x86-64, an operation on floats works in the registers of its values and of its result, instead of copying them through two fixed registers and back: n-body 22% and spectral norm 19% fewer instructions.
-   Operations on floats of one line check only their last result when the others only flow into it (an infinity or a NaN goes through `+`, `-` and `*`): in `dx * dx + dy * dy + dz * dz`, one check instead of five. The panic is the same, at the same place. N-body 16% and spectral norm 9% fewer instructions.
-   A word loaded again at the same index of a list (as `bodies[i]` in each statement) is reused; a copy of a value that nothing changes is that value, with no register of its own: n-body 7% and fannkuch 3% fewer instructions.
-   `float` of a constant `int` is the float, made when compiling, instead of a conversion at run time: spectral norm 2% fewer instructions.
-   A field of an item set again (`bodies[i].vy -= ...` after `bodies[i].vx -= ...`) no longer checks that the list and the item have one owner each when nothing between could have given them another: n-body 19% fewer instructions.
-   The checks of floats of several operations of a block, with nothing to see between them, are one: the exponent of their sum, with the checks of each, in their order, only when it is all ones. The panic is the same, at the same place. N-body 14% fewer instructions.
-   An operation computed again in a block, of the same values (as `i + j` twice in `(i + j) * (i + j + 1)`), is the copy of the first result: spectral norm 4% fewer instructions.
-   The checks of floats grouped in one also take operations whose result is written again later (as the sum of a loop): spectral norm 4% fewer instructions.
-   On x86-64, a constant float is read from a word of the constants (or is an operand of its operation), 0 is made by `xorps` and `float` of an `int` converts it from its own register: spectral norm 7% fewer instructions.
-   A float stored in a field or an item no longer makes the code load again the words it knew that are not floats (as the items of the list and the record of an item); a copy of a value addresses what the value does: n-body 7% fewer instructions.
-   A loop checks whether its task ran long once a round: an inner loop checked at its head too, before its branch that goes back to the outer loop, and so twice at each of its rounds, with the condition of its branch made a value to keep across the check. N-body 4% fewer instructions.
-   A float that cannot be negative (a square, a sum, a product or a quotient of such floats, a square root) is not compared with 0 to be: `math.sqrt(dx * dx + dy * dy)` checks no sign. N-body 1% fewer instructions.
-   A loop that sets fields of items of a list makes the list, and the item at an index the loop keeps, of one owner once before it: its sets no longer check them at each round; the path of a set where the item has one owner goes on without a jump. N-body 7% fewer instructions.
-   The code no longer computes values that nothing reads (as the 0 a comparison dropped for a float that cannot be negative was made for), nor keeps blocks no path reaches, which the code jumped over. N-body 2% fewer instructions.
-   A float is checked finite by subtracting it from itself (not a number when it is not finite) and comparing the difference with itself; a group of checks adds up only the values that no other operation of the group goes on with (an operation of a value that is not finite is not finite, unless it divides by it): n-body 8% and spectral norm 7% fewer instructions.
-   In a loop, a set of a field of an item that still checks whether the item has one owner checks it at the start of the round (or of its block), so that the operations before it are not cut in two (their floats checked in one group): n-body 2% fewer instructions.
-   The slow paths and panics go after the next block that does not go on into the one after it, rather than right after the block they come from, which then jumped over them.
-   The values an `int` local can hold are known as an interval (the items of a `range` inside it, lengths at most 2^57, sums and products of such): a sum, a difference or a product that cannot overflow checks nothing, `x / 2` of an `x` not below 0 is one shift and a division by `float(n)` of an `n` that is never 0 checks no zero. Spectral norm 27% fewer instructions.
-   The hash of a string reads its last bytes as one word (a block of a string holds whole words), a `split` by one byte compares nothing more once the byte is found and a map compares and hashes its string keys without a call more for each: the count of words 13% fewer instructions.
-   A loop that sets items of a list (`perm[i] = perm[j]`), and otherwise only reads it, makes the list of one owner once before it, in the largest loop around that does so: its sets no longer check the count of references of the list. Fannkuch 16% fewer instructions.
-   In a block, an index at which an item of a list was reached is known in range of the list until the index or the length of the list changes (a copy of it too): `perm[i] = perm[j]` after `immut t = perm[i]` checks no bounds. Fannkuch 9% fewer instructions.
-   The check of preemption at the end of a loop branches back to its head itself when the task goes on, instead of to a jump there: each round one jump less. Fannkuch 4% and spectral norm 3% fewer instructions.
-   A record whose fields are numbers, booleans or characters (as `Option[int]` or a `Point` of two `int`), made in a function and only copied, matched and read there, is kept in locals: nothing allocates, counts or frees it. A `map.get(key)` matched at once reads the value where the map holds it. The count of words 4% fewer instructions.
-   A map keeps where it last found a key: `m[key] = n + 1` after `m.get(key)` (or `key in m`, `m[key]`) compares the key with that entry once rather than hashing it and finding it again. The count of words 10% fewer instructions.
-   `text.split(separator)` with a separator of one byte reads the text once, a word of 8 bytes at a time, rather than searching again from each part. The count of words 8% fewer instructions.
-   A copy of a variable whose reads all come before the variable changes again is the variable itself (`perm[i] = perm[j]` no longer copies `i` first); a copy read by a call is propagated as other copies are: fannkuch 9% fewer instructions.
-   A step of one under a comparison checks no overflow: in `while (i < j)`, `i += 1` and `j -= 1` cannot overflow while neither changed since the comparison. Fannkuch 4% fewer instructions.
-   A store to an item of a list no longer forgets the words of lists loaded before it (a list's block is never among the items of one): `perm[i] = perm[j]; perm[j] = t` loads the address of the items once. Fannkuch 2% fewer instructions.
-   A loop over `range(...)` steps its number where each round ends instead of where it takes it: the number and the next one are one register, with no copy each round. Spectral norm 4%, fannkuch 3% and n-body 2% fewer instructions.
-   A loop over `range(...)` that changes no list but its items, and calls nothing, loads before it what its rounds would load again the same: the address of the items of a list it reads and its float constants. Spectral norm 4% fewer instructions.
-   A loop that sets fields of items (`bodies[j].vx += ...`) no longer compares the index with the length of the list before it makes the item alone, where the index is known to be in range: n-body 5% fewer instructions.
-   A group of checks of floats takes up to 10 operations instead of 6 and goes on past the check that a divisor its only operation made is not 0 (a divisor that is not finite is not 0): n-body 6% fewer instructions.
-   On x86-64, a sum or a product of floats is made in the register of its right value when that value is not read after it, as it was of its left one: spectral norm 4% and n-body 2% fewer instructions.
-   After the library made a list or its item alone for a loop, the checks of their owners run again (and pass) instead of the code going on: what the checks loaded, the address of the items and the item, is not loaded again. N-body 3% fewer instructions.
-   On x86-64, an operation on floats reads from memory a value it alone reads, loaded just before it (`subsd xmm3, [item + 24]`): n-body 3% fewer instructions.
-   On x86-64, a group of checks of floats with four values or more to add reads the sticky flags of the processor (`stmxcsr`), which the first value that is not finite set, instead of adding them up: the operations on floats of the checks competed with those of the program for the same units. N-body from 0.73 s to 0.58 s. Under valgrind, which keeps no such flags, each value is checked.
-   `for word in text.split(separator)` makes each part in its turn, without building the list of the parts (as `for i in range(n)` makes each number): the count of words from 0.14 s to 0.12 s.
-   A block that only one block before it goes to reuses the operations that block computed (the side of an `if` the difference computed before it); adding 0 (`offset(nullAddress(), x)` in the library) is a copy: the compiler checks itself with 0.4% fewer instructions.
-   A shift by a count known to be from 0 to 63 (as `8 * (i & 7)` or `n >> 3` of such) checks none: the values an `int` local can hold follow `&` with a value not below 0 and shifts.
-   On x86-64, a constant from -2^31 to -1 is loaded by a `mov` of 32 bits, sign-extended (7 bytes, not 10): the compiler has 1088 fewer `movabs`.
-   `trailingZeros` of `koji:unsafe` (`bsf` on x86-64, `rbit` and `clz` on ARM64) finds the first byte a word of marks marks, as in `split` and `find`, and `for part in text.split(' ')` with a separator written as one byte finds each part with that byte's word made once while compiling: the count of words 7% fewer instructions.
-   Two strings are compared by words: one masked for fewer than 8 bytes (the block of a string holds whole words), else the last one over the end of the one before; the hash of a string masks its last bytes without checking the shift. The count of words 4% fewer instructions; the compiler checks itself with 0.3% fewer.
-   `m[k] = v` right after `m.get(k)` found `k` (`match (m.get(k)) { Some(n) => m[k] = n + 1 ... }`) writes `v` where the get found the value, when the map has one owner and holds an `int` or a `float`: between them only operations on values that change neither the map nor the key, which may be a copy. The count of words from 0.12 s to 0.11 s (18% fewer instructions).
-   `join` copies strings of up to 16 bytes as one or two words (the block of a string holds whole words) where the joined string has room for them; a part of a `split` loop of up to 8 bytes is made with one word, without a call: the count of words from 0.11 s to 0.084 s.
-   The checks of floats of a line and those of the next are one group across a square root (the block after the branch to the panic of a negative number, which a sum of squares never takes, joins the one before it); a check that a divisor is not 0 goes in the group of its division, whose result is then not finite; the loads before a group read by the flags of the processor are reused after it; x86-64 branches on the flags its mask sets. N-body from 0.58 s to 0.53 s.
-   A loop whose rounds change no word of a list (no call, no release, no store but to the items of a list) loads its length and the address of its items once, before it; a slow path in it (laid out in it or after it) loads them again before going back. Fannkuch 8% fewer instructions (a reversal of its first items 12 instructions an item instead of 14); building the compiler takes 0.9% more.
-   A loop whose index only grows (or only shrinks) by a constant, or does not change, from what it holds before the loop, and that the head compares with the other side (`for i in range(n)`, `while (i < j) { ... i += 1; j -= 1 }`), checks its indices (plus a constant, against a bound the loop does not change) once, before it: when the first and last values are in range, the loop runs without the checks; else it runs as written, with its panics in their places. The comparisons known before it (a start of 0, a length that is not negative) are left out. Fannkuch from 0.28 s to 0.25 s (13% fewer instructions: its copy and rotation loops, and the reversal of its first items); building the compiler takes 1.1% more.
-   A small loop with no loop in it (16 instructions) runs two rounds at a time: its blocks once more after it, each round with its own test. Only the second checks for preemption; the values of a round only get registers of their own in the second. Fannkuch from 0.23 s to 0.21 s (7% fewer instructions), spectralnorm 4% fewer instructions; building the compiler takes 1.6% more.
-   A function of up to 8 instructions that calls one too large to inline (more than 8 blocks or 40 instructions) is inlined, with that call: the lookups of maps go through `noted` and `positionOf` without their calls. The count of words from 0.107 s to 0.099 s (4% fewer instructions); building the compiler takes 0.5% more.
-   A small function that reads the bytes of a string or the items of a list by their address is inlined too: the string or the list it is given lives until the inlined body ends, as it would for a call. The count of words splits its lines with no call (2% fewer instructions); building the compiler takes 1% more.

## 0.6.1 (preview)

### Fixed

-   Texts that 0.6.0 took for comments when `//` became `#` are as they were: the URIs `file://` of the language server, the target of a request in absolute form that `http.serve` reads (`http://host/path`), and the table of long names of an archive (`//`) that the linker skips.

## 0.6.0 (preview)

### Breaking changes

-   Line comments now begin with `#` instead of `//`.
-   Block comments (`/* ... */`) have been removed.
-   `//` is now the root operator.

### Added

-   Root and compound root assignment operators (`//` and `//=`).
-   `math.root` for computing roots and handling mathematical errors.
-   The benchmarks of the generated code (`bench/run.sh`): binary trees, fannkuch, n-body, spectral norm and a count of words, each in Koji and in safe Rust (`rustc -O`, its standard library only), checked to print the same and timed. Koji takes 0.5 to 9 times Rust's time on them for now (binary trees are faster, by Koji's allocator); the goal of 1.0 is 1.2 at most.

### Changed

-   The lexer, formatter, language server and syntax highlighting now support the new comment syntax.
-   `kojic test` shows the exit status of a test that ends with nothing on its standard error output (as one stopped by an exception of the processor on Windows), in decimal and in hexadecimal.
-   A `while (true)` with no `break` of its own never ends, as `panic` does: a function can end with one whose body returns, with no `return` after it.
-   The seeds of the compiler (`bootstrap/seed/`) are kept as they are, not compressed: building Koji needs nothing but the repository (no `gzip`, no PowerShell on Windows). Git compresses them itself, so the repository weighs about the same.

### Faster

-   A conversion to `float` no longer waits for the one before it (`cvtsi2sd` kept the register of its last result): loops of floats about twice as fast (spectral norm from 1.45 s to 0.69 s).
-   Division and remainder of an `int` by a constant power of two are shifts.
-   A field of an item of a list is set in place when the list and the item have one owner, without a call.
-   A loop no longer drops again, at each round, the values that died before it.

## 0.5.0 (preview)

A preview of Koji whose generic code can own resources: a type parameter declared `[take T]`
accepts move-only values (files, types with `drop`), and a map can hold them, as a list could. The
methods of a module are now private unless exported, as everything else in it, and the names of
the standard library follow those of the language. Expect breaking changes before 1.0: this one
has three (below).

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.5.0-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.5.0-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.5.0-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.5.0-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.5.0-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### Breaking changes

-   **A method is private to its module unless declared with `export`,** as everything else in a
    module is: `export function Point.origin(): Point`. Modules that export types now mark the
    methods others use, and keep their helpers to themselves (the standard library had
    `group.finish()` and `regex.noTables()` in sight). `display` and `drop` take no `export`: they
    run wherever a value is shown or dropped.
-   **Names of the standard library.** In `json`, the variant `Bool` is `Boolean` and `asBool` is
    `asBoolean`, as the type `boolean` is named. In `system`, the method `output()` of a `Command`
    is `capture()`, as the function `capture` that it runs.
-   **Calling a method that changes a variable (`seen.push(name)`) is not reading it,** as the rule
    of unread variables says: a list filled and never read is an error. A method that also gives a
    value (`items.pop()`) reads it.

### Move-only values in generic code

-   A type parameter declared `[take T]` accepts move-only values: `type Box[take T]`,
    `function keep[take T](take value: T): T`. Its code moves a `T`, never copies it. Without
    `take`, `Box[file.File]` says that the parameter needs it, rather than that type parameters
    cannot be move-only values yet.
-   A map can hold move-only values, as a list can: `map[key]` uses one in place and `remove` takes
    it out (`get` and `values`, which copy, are errors for them).
-   A field can be moved out of a variable that owns its value (`immut left = pair.left`); the
    variable cannot be used after it, and its other fields are dropped there. Not when the type has
    a `drop`, which runs on the whole value.

### The standard library

-   `text.bytes()` gives the bytes of a string in UTF-8, and `bytes.text()` the string of a list of
    bytes: a `Result[string, TextError]`, whose `InvalidUtf8(at)` says where the bytes stop being
    UTF-8. `hash` uses them in place of the encoding it wrote itself.
-   `hash.sha256Bytes` and `hash.sha512Bytes` give the digests of bytes, as SHA-3 and SHAKE did.

### The compiler

-   A function declared inside another can call itself, and a type can be declared inside a
    function, rather than stopping the compiler with "not supported". A nested function, like an
    anonymous one, cannot have `mut` or `take` parameters nor type parameters, which the checker
    now says.
-   A nested function can use the variables around the function it is declared in, and `?` can wrap
    an error in a type of another module, rather than stopping the compiler with "not supported".
-   What the checker accepts and the compiler cannot compile is reported as a bug of the compiler,
    rather than "not supported by 'kojic build' yet (use 'kojic run')": both compile the same way.
-   The reserved words `async`, `await`, `default` and `fallthrough` give errors that point to what
    Koji has instead (tasks of ordinary code, `wait()`, the wildcard `_`); used as a name, each of
    them (and `var`, `const` and `let`) says it is a reserved word.

### Fixes

-   Assigning to an item of a list, a field or a value of a map (`pool.main = open('b')`) drops the
    move-only value it replaces, as assigning to a variable does: the old value was never dropped.
-   `make() is Some` drops the move-only value that `make()` gave, which was never dropped.

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.4.1 (preview)

A preview of Koji that fixes a bug of the compiler: a variable at the top level of a file named
like the built-in function or the constructor it calls. Expect breaking changes before 1.0.

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.4.1-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.4.1-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.4.1-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.4.1-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.4.1-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### The compiler

-   A variable at the top level of a file can take the name of the built-in function or the
    constructor it calls (`immut range = range(3)`, `immut Some = Some(1)`), as in a function,
    rather than stopping the compiler with "not supported".

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.4.0 (preview)

A preview of Koji whose tasks run on all the processors: a program that starts tasks runs them on
one thread of the system for each processor it may use, with no change to its code, and still
without data races, since tasks share values only through channels and shared values. Programs on
Windows call Win32 themselves, without the C library, and those on macOS call only the thin
functions of libSystem. Expect breaking changes before 1.0: this one has four (below).

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.4.0-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.4.0-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.4.0-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.4.0-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.4.0-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### Breaking changes

-   **A function sees only the `immut` variables around it.** A closure or a nested function that
    reads a `mut` variable of the function around it is an error (it kept a copy, which went stale
    once the variable changed): give its value to an `immut` variable first, or pass it as a
    parameter.
-   **The `mut` variables of a module belong to the code at its top.** A function, a method or a
    closure can no longer read or change one, since tasks on other threads may run it at the same
    time: pass it as a parameter, give its value to an `immut` variable, or keep it in a
    `task.shared` value. An exported variable must be `immut`.
-   **A variable that is never read, and an import that is never used, are errors.** A `for mut`
    variable changed and never read changed a copy that was lost: the message shows how to change
    the list by index.
-   **The functions of a `foreign` block run at once.** A block with a `blocking` function ran its
    functions one at a time, so a blocking call held the library while it waited (a task in
    `accept` kept the others from reading their connections, and a read that waited for a write of
    the same block waited forever). A block of a library that is not safe for threads must now be
    marked `exclusive` (`foreign 'name' exclusive { ... }`): its functions, blocking or not, then
    run one at a time.

### Tasks on several threads

-   Tasks run on one thread for each processor the program may use (`KOJI_THREADS` chooses),
    started with the second task: a program with one task starts none. Each thread has a queue of
    its own and takes from the others when it has nothing to run; a task that another wakes runs
    next on its thread, so that two tasks that take turns stay together.
-   Each thread has an allocator of its own; a block freed by another thread goes back to the
    thread that made it.
-   A value counts its references atomically only once it crosses to another task (the function of
    a task, a value sent or shared): every other value keeps its plain count.
-   On 4 threads: 100,000 exchanges between two tasks take 0.04 s (1.2 s with one queue for all),
    20,000 small tasks 0.09 s (3.5 times faster than one thread), and 8 tasks that change one
    shared value as fast as one thread.
-   A shared value is taken by the task that finds it free; a task that has waited for it a
    millisecond gets it before the tasks that come after.
-   What tasks print never mixes, and comes out in the order they printed it.

### Windows and macOS

-   Programs for Windows import only `kernel32`, `ws2_32` and `bcrypt`, not the C library
    (`ucrtbase`): files, directories, pipes and the programs a program runs by Win32, with paths,
    arguments and variables of the environment of any characters (in UTF-8 for Koji, UTF-16 for
    Windows).
-   The runtime on macOS no longer calls stdio: its streams are its own, over `open` and `read`.

### The standard library

-   `file.isLink` tells whether a path is a symbolic link, whatever it points to.
-   `hash` has SHA-3 and SHAKE: `sha3256`, `sha3512`, `shake128` and `shake256` (with an output
    length), each also on bytes (`sha3256Bytes`...).

### The compiler

-   Faster code for lists and loops: a list a `for` went through is released when the loop ends
    (changing it after the loop no longer copies it), values read from a global are borrowed, and
    an item is changed after its last read in a loop.
-   The language server hints where a loop copies a value it could keep (a change inside a value
    read into a variable that is read after the change).
-   `kojic fmt` and `kojic test` over a directory no longer follow links to directories.

### Fixes

-   An item read from a global could be freed by a call that changed the global while it read the
    item (`emptied(mut points, points[0])`).

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.3.1 (preview)

A preview of Koji that fixes two bugs of reading text: JSON strings with escapes that JSON does not
define, and strings of Koji that the file ends in. Expect breaking changes before 1.0.

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.3.1-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.3.1-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.3.1-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.3.1-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.3.1-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### The standard library

-   `json.parse` now rejects escape sequences that JSON does not define and unescaped control
    characters in strings, rather than accepting them as text.

### The compiler

-   A string or a template string that the file ends in without its closing quote is a syntax
    error where it starts, rather than a string of the rest of the file.

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.3.0 (preview)

A preview of Koji whose programs on Linux need nothing of the C library: a program that calls no
shared library is a static executable, which the kernel starts and which calls the kernel itself,
so that the same file runs on any distribution of Linux. Programs on macOS and Windows do not
change. Expect breaking changes before 1.0.

```sh
$ kojic build hello.kj
$ file hello
hello: ELF 64-bit LSB executable, x86-64, version 1 (SYSV), statically linked
```

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.3.0-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.3.0-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.3.0-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.3.0-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.3.0-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### Linux without the C library

-   A program that calls no shared library (no `foreign` block) is a static executable: no
    dynamic loader, no library needed. It starts at its own entry, keeps its environment, and ends
    by the kernel. `kojic` itself is one.
-   The runtime calls the kernel for everything it asks of the system: memory, the poller, pipes,
    files, directories, sockets, the programs a program runs (`system.run`, `system.capture`), the
    threads that help, random bytes and the name of the system. The clocks are read through the
    vDSO, without entering the kernel.
-   **The names of hosts are found by a resolver of Koji's own**: a name that is an address is
    that address; else `/etc/hosts` gives it; else DNS, asked of the servers of
    `/etc/resolv.conf` (its domains of search, `timeout` and `attempts`), by TCP when the answer
    does not fit in UDP, while the other tasks go on. What `nsswitch.conf` adds (mDNS, LDAP,
    `systemd-resolved` through NSS rather than through its server in `/etc/resolv.conf`) is not
    seen: a name only these give is no longer found.
-   A program with `foreign` blocks is linked dynamically, as before, and is started by the C
    library, whose threads run its blocking foreign functions; the variables a C function adds
    to the environment (`setenv`) are seen by `system.env`.

### The runtime

-   Dividing decimals is much faster: the division of 128 bits goes by words of 64 bits
    rather than bit by bit (a million readings of `time.monotonic` take 0.3 s rather than 1.85 s).

### Tools

-   `kojic fmt` keeps a `match` arm that starts with an operator (`-2 => ...`) in place, rather
    than indenting it as the continuation of the line above.
-   The links of the Markdown files are checked by CI, and each week.

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.2.4 (preview)

A preview of Koji that fixes the allocator of 0.2.3, whose pages given back to the system could
crash a large program on Windows and grow the addresses of one on Linux.
Expect breaking changes before 1.0.

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.2.4-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.2.4-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.2.4-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.2.4-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.2.4-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### The runtime

-   A page of the allocator whose blocks were all free, beyond the 8 it keeps, gave its memory back
    to the system, header included, then had its header written and read: on Windows an access
    violation (building the compiler met it), on Linux the pages after it in their list lost, so
    that each round of allocations took new ones (four rounds of texts took 511 MB of addresses
    rather than 76 MB). The first 4 KB of such a page, with its header, now stay.

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.2.3 (preview)

A preview of Koji with memory of its own: programs take their memory from an allocator written in
Koji rather than from `malloc` of the C library, and copy and compare bytes with functions written
in Koji, as fast as glibc's on the benchmarks. `kojic check` is some 10% faster.
Expect breaking changes before 1.0.

```koji
// Texts of 100 bytes dropped, then as many of 400: the memory of the first serves the second.
for size in [100, 400] {
    mut texts: string[] = []

    for i in range(100000) {
        mut text = ''

        for _ in range(size / 10) {
            text += '0123456789'
        }

        texts.push(text)
    }

    print(`${texts.length()} texts of ${texts[0].length()} bytes`)
}
```

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.2.3-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.2.3-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.2.3-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.2.3-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.2.3-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### The runtime

-   The memory of programs comes from an allocator of Koji's own (`koji:memory`), over pages of the
    system, rather than from `malloc` of the C library. Blocks are of classes of sizes, on pages of
    one class each; a page whose blocks are all free serves any class next, so that the memory a
    program gives back in blocks of one size serves blocks of another, and memory not needed goes
    back to the system. Against glibc's: the same times on the benchmarks of lists, texts and maps,
    a peak of memory some 10% higher.
-   Copying, comparing and finding bytes are functions written in Koji, rather than `memcpy`,
    `memcmp`, `memchr` and the others of the C library. With the allocator, programs on Linux take
    from the C library only what the operating system gives (see "The C library only where the
    system asks for it" in `doc/internals.md`, the plan of the next steps).
-   A function of the runtime is called without an adapter when there is nothing to convert:
    `kojic check` of the compiler some 10% faster, with the two changes above.

### Editors

-   The TextMate grammar (`editors/textmate`, which the extension for VS Code and other editors
    take) colors the code of `${...}` in a string as code with every theme, and a block inside it
    no longer ends it at its `}`.

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.2.2 (preview)

A preview of Koji whose floats are exact always: `**`, `math.pow` and the logarithms of floats give
the float nearest to the exact result in every case, no rare one left, and the square root, the
reading of floats and `math.floor`, `math.ceil` and `math.round` are many times faster. Expect
breaking changes before 1.0.

```koji
import math

print(float(262143) ** float(3), math.sqrt(float(2)), math.round(float(-2.5))) // 0x1.fffe80006p53 Ok(0x1.6a09e667f3bcdp0) -3
```

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.2.2-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.2.2-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.2.2-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.2.2-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.2.2-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### The runtime

-   `**`, `math.pow` and the logarithms of floats are correctly rounded always, with no rare case
    left: they are computed with big integers, with as many bits as it takes to decide the float,
    and exactly when the result is the middle of two floats. A double-double phase with proven
    bounds decides nearly every result first: a power takes about 0.5 µs.
-   `math.sqrt` of a float is the instruction of the processor (some 6 ns, from 365), and
    `float('...')` reads 17 digits and more without big integers, by the tables of Ryu (under
    1 µs, from 27): both still correctly rounded.
-   `math.floor`, `math.ceil`, `math.round` and `int(f)` of a float are computed from its int part
    in the program itself, some 3 ns rather than 10 to 18. `float(-2.5)` and the like are floats
    found while compiling, as `float(2.5)` was.

### The compiler

-   A source that is not UTF-8 (saved in Latin-1 by some editors) says where and what to do:
    `error: main.kj:20:21: the file is not UTF-8 (byte 0xE3); save it as UTF-8`, rather than
    `stream did not contain valid UTF-8`.
-   What differs by operating system is in one module for each, in the compiler (its formats, its
    linker, its conventions) and in the runtime (`koji:os`, `koji:host`): the common code names no
    system, and a system is added or dropped in its own files (see `doc/internals.md`).

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.2.1 (preview)

A preview of Koji with the mathematics of floats in Koji itself: the functions of floats no longer
come from the system's C library (`libm`), and they give the same results on every system, the
float nearest to the exact result. Expect breaking changes before 1.0.

```koji
print(float(2) ** float(0.5), float(1.0001) ** float(10000)) // 0x1.6a09e667f3bcdp0 0x1.5bec34aabbfd3p1
print(float('2.2250738585072011e-308'), float(-5.5) % float(2)) // Ok(0x0.fffffffffffffp-1022) -0x1.8p0
```

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.2.1-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.2.1-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.2.1-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.2.1-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.2.1-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### The runtime

-   `math.sqrt`, `**`, `math.pow`, `%`, `math.floor`, `math.ceil` and `math.round` of floats are
    written in Koji, correctly rounded, and the same on every system: the last digit of a float is
    never a matter of the system's library. A power takes longer than in C (about 0.4 µs).
-   `float('...')`, the literals of floats and the conversion of decimals to floats read the float
    correctly rounded, from any number of digits, without `strtod`.
-   Programs on Linux no longer link `libm`: the runtime needs the C library only for the
    operating system.

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.2.0 (preview)

The second preview of Koji: methods of lists that take functions, look-around in regular
expressions, a formatter, and documentation in the editor. Programs compiled by Koji are now free
of its license. Expect breaking changes before 1.0.

```koji
import regex

immut prices = [12.5, 3, 40, 7.25]
immut doubled = prices.filter((p) => p < 10).map((p) => p * 2)
print(doubled, prices.reduce(0.0, (sum, p) => sum + p)) // [6, 14.5] 62.75
print(prices.any((p) => p > 30), prices.find((p) => p > 100)) // true None

// Look-around: the amounts in dollars, not the others.
match (regex.compile('(?<=\\$)\\d+(?:\\.\\d+)?')) {
    Ok(dollars) => print(dollars.findAll('$15, 20 euros, $7.50').map((m) => m.value)) // ['15', '7.50']
    Err(error) => print(error)
}
```

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.2.0-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.2.0-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.2.0-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.2.0-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.2.0-windows-x64.zip` |

`SHA256SUMS` has the checksums of the packages. For VS Code, the extension
[Koji](https://marketplace.visualstudio.com/items?itemName=koji-language.koji) (also on
[Open VSX](https://open-vsx.org/extension/koji-language/koji)) colors the code and runs the
language server of `kojic`.

### The language

-   Lists have `map`, `filter`, `reduce`, `any`, `all` and `find`, which take a function whose
    parameters need no types: `numbers.filter((x) => x > 0).map((x) => x * 2)`. They go through
    the list at once and give a value: no iterators to learn.
-   The parameters of an anonymous function given to a generic function or method take the types
    its other arguments tell: `result.mapErr((e) => ...)` and `apply((x) => x + 1, 4)` need no
    types written.

### The standard library

-   `regex` has look-around: `(?=...)`, `(?!...)`, `(?<=...)` and `(?<!...)`. A look-behind can
    have any length (`(?<=ab+)c`), and matching stays proportional to the length of the text:
    no pattern can take exponential time.

### Tools

-   `kojic fmt` writes code in the one style of Koji, with no options: the spaces, the
    indentation, the quotes and the blank lines, the lines kept as written. `kojic fmt --check`
    lists the files that are not in the style, for CI. What it writes is checked to be the same
    program, and a file that does not parse is left as it is.
-   The language server formats files (Format Document, and when saving in VS Code), and shows the
    comment right above a declaration as its documentation, with its type: in the file, in the
    modules it imports, and for the standard library.
-   On macOS, Koji's linker links the libraries of `foreign` blocks too (a `.dylib`, or the stub
    in the SDK of a library of the system): building a program needs no linker of the system.

### The license

Koji is now licensed under the Apache License 2.0 with LLVM Exceptions: a program compiled by
Koji, which has its runtime and standard library built in, may be distributed without the license
or the notice of Koji. `NOTICE` names the data of others in the standard library (the certificate
authorities of Mozilla, the Unicode Character Database). To report a vulnerability, see
`SECURITY.md`.

### Known limits

-   Tasks run on one thread.
-   `regex` has no backreferences.
-   `break` and `continue` leave only the innermost loop (there are no labels).
-   The code is about 1.3 times as slow as C compiled by gcc (measured on the compiler itself).

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.

## 0.1.0 (preview)

The first release of Koji, a statically typed language that aims to be simple, readable and
fast, compiled to machine code by a compiler written in Koji. It is a preview: try it, and tell us
what is missing or wrong. Expect breaking changes before 1.0.

```koji
import http
import task

type Shape = {
    Circle(radius: decimal)
    Square(side: decimal)
}

function area(shape: Shape): decimal {
    return match (shape) {
        Circle(radius) => 3.14 * radius * radius
        Square(side) => side * side
    }
}

// Errors are values: `?` passes them on.
function half(text: string): Result[int, ParseError] {
    immut n = int(text)?
    return Ok(n / 2)
}

print(area(Circle(2)), area(Square(1.5)), 0.1 + 0.2) // 12.56 2.25 0.3
print(half('42'), half('x')) // Ok(21) Err(InvalidNumber('x'))

// Requests at the same time, on one thread.
immut pages = task.all([
    () => http.get('https://example.com'),
    () => http.get('https://example.org'),
])
```

### Getting it

Download the package of your platform below, unpack it and put its directory on your `PATH`:

| Platform | Package |
| --- | --- |
| Linux, x86-64 | `koji-0.1.0-linux-x64.tar.gz` |
| Linux, arm64 | `koji-0.1.0-linux-arm64.tar.gz` |
| macOS, Apple silicon | `koji-0.1.0-macos-arm64.tar.gz` |
| macOS, Intel | `koji-0.1.0-macos-x64.tar.gz` |
| Windows, x86-64 | `koji-0.1.0-windows-x64.zip` |

```sh
tar -xzf koji-0.1.0-linux-x64.tar.gz
export PATH=$PWD/koji-0.1.0-linux-x64:$PATH
kojic run hello.kj
```

`SHA256SUMS` has the checksums of the packages. On macOS, a downloaded `kojic` is quarantined:
`xattr -d com.apple.quarantine koji-0.1.0-macos-arm64/kojic` lets it run. Koji also builds from
its repository with nothing but `gzip` (`bootstrap/build.sh`, or `bootstrap\build.cmd` on Windows):
see [Getting Started](https://github.com/koji-language/koji/blob/main/doc/getting-started.md).

### The language

-   Strong, static typing with inference: `int`, `float`, `decimal` (exact, the default of
    literals with a point), `string`, `char`, `byte`, `boolean`, lists, maps, sets, records and
    sum types.
-   `match` with guards and exhaustiveness, `if` as an expression, no `null` (`Option`), errors as
    values (`Result` and `?`), panics for bugs, no exceptions.
-   Value semantics with copy-on-write, move-only types with `drop`, `mut` and `take` parameters.
-   Generics with the `equatable` and `orderable` constraints, methods, closures that capture a copy.
-   Modules with mandatory `export`, opaque types, packages from repositories of git (`koji.mod`,
    `koji.sum`, minimal version selection).
-   Tasks in groups, channels and shared values, on one thread; no call blocks the other tasks,
    and a task that computes is preempted.
-   `test` blocks and `kojic test`; `foreign` blocks for the functions of libraries of the system.

### The standard library

`cli`, `datetime`, `file`, `hash`, `http` (a client with TLS 1.3 written in Koji, and a server),
`json`, `math`, `path`, `regex`, `system` (programs run with an input, a directory and an
environment), `task` and `time`.

### The compiler

-   `kojic` is written in Koji and builds itself from a seed of its own executables: building
    Koji needs no C compiler, no Rust, nothing but `gzip`. Its own tests are written in Koji too.
-   It generates machine code itself (x86-64 and arm64) and links executables with its own linker
    (ELF, Mach-O and PE), the shared libraries of `foreign` blocks included on Linux and Windows.
-   `kojic run`, `build`, `check`, `test`, `lsp` (a language server), `init`, `add`, `update`,
    `version`. A [VS Code extension](https://github.com/koji-language/koji-vscode) gives the
    highlighting and the language server; the TextMate grammar is in `editors/textmate/`.

### Platforms

| Platform | Tested |
| --- | --- |
| Linux, x86-64 | the whole test suite, in CI |
| Linux, arm64 | the whole test suite, in CI |
| macOS, arm64 and x86-64 | the whole test suite, in CI (macOS 15) |
| Windows, x86-64 | the programs of the test suite, in CI (Windows Server 2022), and under Wine |

### Known limits

-   Tasks run on one thread.
-   `regex` has no look-around.
-   The parameters of an anonymous function given to a generic method (`.mapErr((e) => ...)`)
    need their type written.
-   On macOS, the libraries of `foreign` blocks are linked by the linker of the system.
-   The code is about 1.3 times as slow as C compiled by gcc (measured on the compiler itself).

### Feedback

Issues and ideas are welcome at https://github.com/koji-language/koji/issues.
