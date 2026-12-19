# Changelog

## Unreleased

### Added

-   The benchmarks of the generated code (`bench/run.sh`): binary trees, fannkuch, n-body, spectral norm and a count of words, each in Koji and in safe Rust (`rustc -O`, its standard library only), checked to print the same and timed. Koji takes 0.5 to 9 times Rust's time on them for now (binary trees are faster, by Koji's allocator); the goal of 1.0 is 1.2 at most.

### Changed

-   `kojic test` shows the exit status of a test that ends with nothing on its standard error output (as one stopped by an exception of the processor on Windows), in decimal and in hexadecimal.
-   A `while (true)` with no `break` of its own never ends, as `panic` does: a function can end with one whose body returns, with no `return` after it.
-   The seeds of the compiler (`bootstrap/seed/`) are kept as they are, not compressed: building Koji needs nothing but the repository (no `gzip`, no PowerShell on Windows). Git compresses them itself, so the repository weighs about the same.

### Faster

-   A conversion to `float` no longer waits for the one before it (`cvtsi2sd` kept the register of its last result): loops of floats about twice as fast (spectral norm from 1.45 s to 0.69 s).
-   Division and remainder of an `int` by a constant power of two are shifts.
-   A field of an item of a list is set in place when the list and the item have one owner, without a call.
-   A loop no longer drops again, at each round, the values that died before it.

## 0.6.0 (preview)

### Breaking changes

-   Line comments now begin with `#` instead of `//`.
-   Block comments (`/* ... */`) have been removed.
-   `//` is now the root operator.

### Added

-   Root and compound root assignment operators (`//` and `//=`).
-   `math.root` for computing roots and handling mathematical errors.

### Changed

-   The lexer, formatter, language server and syntax highlighting
    now support the new comment syntax.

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
