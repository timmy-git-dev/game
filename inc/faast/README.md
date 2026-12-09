# faast

Small header-only C++ helper libraries for the **Game** project (C++ ).

| File | Namespace / Class | Purpose | Status |
|---|---|---|---|
| `DevMode.hpp` | `Dev` (class) | Colored console output with several debug levels | Usable (v0.5) |
| `fastlane.hpp` | `FL` (namespace) | Quality-of-life helpers (math, timing, SDL2 shortcuts, ...) | In development |

---

## Table of contents

1. [Why these files exist](#why-these-files-exist)
2. [Installation](#installation)
3. [DevMode.hpp](#devmodehpp)
4. [fastlane.hpp](#fastlanehpp)
5. [Conventions](#conventions)
6. [Ideas and planned changes](#ideas-and-planned-changes)

---

## Why these files exist

Writing a game means writing the same small things again and again: printing debug messages, clamping a value, measuring how long something takes, checking whether an SDL call failed. Doing this by hand in every file is slow and makes the code messy.

faast solves this with two tiny libraries:

- **DevMode.hpp** gives you one clean way to print messages. Info, warnings and errors look different, and you can switch whole groups on or off without deleting a single line of code.
- **fastlane.hpp** collects the small everyday helpers ("quality of life" functions) so you can stay in the fast lane and focus on the game itself.

Design goals:

- **Header-only.** Copy the files, include them, done. No build system changes.
- **No dependencies** beyond the C++ standard library (SDL2 helpers in `fastlane.hpp` will be optional).
- **Beginner friendly.** Short, readable function names and one-line usage.
- **Pro friendly.** Templates, a namespace, `constexpr` where possible, no hidden global state.

---

## Installation

1. Put the files in `src/faast/`:

   ```
   Parkour-Guy/
   └── src/
       └── faast/
           ├── DevMode.hpp
           ├── fastlane.hpp
           └── README.md
   ```

2. Include what you need:

   ```cpp
   #include "faast/DevMode.hpp"
   #include "faast/fastlane.hpp"
   ```

   This works when `src` is on your include path. Otherwise adjust the path to match your project setup.

**Requirements:** a C++20 compatible compiler (tested style: MSVC / MinGW on Windows).

---

## DevMode.hpp

An output API. Messages are only printed when the matching mode is switched on, so you can leave all your debug lines in the code and simply turn them off for release.

### Quick start (beginners)

```cpp
#include "faast/DevMode.hpp"

int main() {
    Dev dev;                         // 1. create the object once

    dev.activateTerminal(true);      // 2. switch on what you need
    dev.activateDevMode(true);

    dev.info("Game started");        // 3. print messages
    dev.Debug("Player spawned");
    dev.Warning("Texture missing");
    dev.Error("Could not open window");
}
```

### Modes

There are three switches. All of them are off by default.

| Switch | Function | What it enables |
|---|---|---|
| Terminal | `activateTerminal(true)` | `info()` and `onlyInfo()` |
| DevMode | `activateDevMode(true)` | `Debug()` and `Warning()` |
| UltraDebug | `activateUltraDebugMode(true)` | `UltraDebug()` |

`Error()` is **always** printed, no switch needed.

### Command reference

| Command | Prints | Color | Needs |
|---|---|---|---|
| `dev.info(x)` | `[Info] x` | cyan | Terminal |
| `dev.onlyInfo(x)` | `[Info] x` | cyan | Terminal on, DevMode and UltraDebug **off** |
| `dev.Debug(x)` | `[Debug] x` | green | DevMode |
| `dev.Warning(x)` | `[Warning] x` | yellow | DevMode |
| `dev.Error(x)` | `[Error] x` | red | nothing (always) |
| `dev.UltraDebug(x)` | `[UltraDebug] x` | cyan | UltraDebug |
| `dev.DevModeTest()` | Shows whether DevMode is active, plus the version | none | nothing |
| `dev.activateTerminal(b)` | | | |
| `dev.activateDevMode(b)` | | | |
| `dev.activateUltraDebugMode(b)` | | | |

`x` can be anything that works with `std::ostream` (`std::string`, `const char*`, numbers, ...).

### Details (advanced)

- All print functions are templates: `template <typename T> void Debug(const T& value)`.
- `Debug`, `Warning`, `info`, `onlyInfo` and `UltraDebug` write to `std::clog`, `Error` writes to `std::cerr`. You can redirect the streams independently.
- Colors use ANSI escape codes (`\033[...m`). Windows Terminal and current Windows 10/11 consoles support them; older consoles may need virtual terminal processing enabled.
- The `activate...` functions are templates that accept anything convertible to `bool`.
- The class is header-only. Member functions defined inside the class body are implicitly `inline`, so including the header in several `.cpp` files is safe.

### Typical usage pattern

```cpp
Dev dev;
dev.activateTerminal(true);
dev.activateDevMode(true);

dev.DevModeTest();               // quick check that everything is on
dev.Debug("Frame time: " + std::to_string(ms) + " ms");
```

---

## fastlane.hpp

> **Status: in development.** This section is the reserved place for the documentation. The function list below will be filled in as the functions are written.

Everything lives in the namespace **`FL`**. Instead of an object like `dev.info(...)` you call functions directly:

```cpp
#include "faast/fastlane.hpp"

// Pattern: FL::name(arguments)
// Example (once implemented): FL::clamp(value, 0, 100);
```

Why a namespace? It keeps short names like `clamp` or `lerp` from colliding with other libraries, and it makes it obvious in your code where a helper comes from.

### Function reference

| Function | Description | Since |
|---|---|---|
| `FL::...` | *to be added* | - |

Add one row per function. Keep the description to one line and mention the return value if it is not obvious.

### Template for documenting a new function

```
#### FL::name(args)
What it does in one sentence.

- Parameters: ...
- Returns: ...
- Example: `FL::name(...)`
- Notes: edge cases, performance, SDL2 requirement, ...
```

### Planned categories

- **Math:** clamp, lerp, sign, angle helpers
- **Timing:** stopwatch / delta time
- **SDL2:** error-checking shortcuts, rectangle collision
- **Misc:** small utilities that do not fit elsewhere

---

## Conventions

- Short, readable names; one function does one thing.
- New functionality goes into the matching file, and gets a row in this README.
- Every public function has at least one usage example.
- Keep the files header-only and dependency-free unless a feature clearly needs more (then make it optional).

---

## Ideas and planned changes

### DevMode.hpp

**Bugs and inconsistencies to fix**

- [ ] `info()` ends its output with a green color code instead of a reset, so following output stays green.
- [x] `DevModeTest()` prints a stray `!` after "Version:".
- [ ] The class is named `Dev`, while the old documentation used `DevMode`. Decide on one name and use it everywhere.
- [ ] Internal version is `0.5`, the old documentation said version 3. Keep one version number and update it with every release.
- [ ] `UltraDebug` is cyan in code but documented as blue. Pick one (blue is `\033[34m`).
- [ ] The `activate...` functions can only switch **on**. `activateDevMode(false)` currently does nothing.
- [ ] Rename `TerminalActivatet` to `TerminalActivated`.

**Ideas**

- [ ] Consistent naming: all lower case (`info`, `debug`, `warning`, `error`) or all upper case first letter, not mixed.
- [ ] Enable ANSI colors automatically on Windows (`SetConsoleMode` with `ENABLE_VIRTUAL_TERMINAL_PROCESSING`).
- [ ] Optional timestamps in front of each message.
- [ ] Optional log to file in addition to the console.
- [ ] Formatting support, for example `dev.Debug("x = ", x, ", y = ", y)` with multiple arguments.
- [ ] Possible source location info (file and line) for warnings and errors.
- [ ] A compile-time switch (`#define`) that removes all debug calls from release builds completely.
- [ ] Integration with `fastlane.hpp`: log timer results and SDL2 errors automatically.

### fastlane.hpp

- [ ] Create the file with the `FL` namespace and `#pragma once`.
- [ ] Math helpers: `clamp`, `lerp`, `sign`, degrees/radians conversion.
- [ ] Stopwatch and delta-time helper.
- [ ] SDL2 shortcuts: rectangle collision test, checked init/create functions that report errors.
- [ ] Make SDL2-dependent parts optional (separate section or macro) so the rest works without SDL2.
- [ ] Use `constexpr` and `noexcept` where possible.
- [ ] Fill the function reference table in this README for every new function.
- [ ] Decide on a shared version number for all faast files.