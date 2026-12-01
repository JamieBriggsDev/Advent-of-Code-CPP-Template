# Advent of Code 2026

My C++26 solutions to [Advent of Code 2026](https://adventofcode.com/2026).

## Requirements

- GCC 16+ (or another compiler with C++26 support)
- CMake 3.30+ and Ninja
- googletest is downloaded automatically by CMake; nothing to install.

## Starting a new year

This repo is set up as a template. For a new event, create a repo from it, then set the year:

```shell
scripts/set-year.sh 2027
```

That updates `AOC_YEAR` in `CMakeLists.txt` (used by the binary's help text and by
`scripts/new-day.sh` for downloads) and the year in this README. Re-run `cmake --preset release`
afterwards so the build picks it up.

## Starting a new day

```shell
scripts/new-day.sh 3
```

This creates:

| File | What to do with it |
|---|---|
| `cpp/day03/Day03.h`, `Day03.cpp` | Write the solution in `partOne` / `partTwo` |
| `tests/day03/Day03Tests.cpp` | Fill in the expected Example answers, delete the `GTEST_SKIP()` lines |
| `examples/day03.txt` | Paste the Example Input from the puzzle text |
| `input/day03.txt` | Your Puzzle Input, downloaded automatically if a session is set up (see below) |

The Day registers itself with `REGISTER_DAY(3, Day03)`, so nothing else needs editing. **You never edit
any `CMakeLists.txt`**: every `.cpp` under `cpp/` and `tests/` is picked up on the next build.

If Part Two's example differs from Part One's, put it in `examples/day03-2.txt`; it's used for Part Two
automatically.

### Downloading Puzzle Input automatically (optional, one-off setup)

1. Log in at [adventofcode.com](https://adventofcode.com).
2. Open DevTools (F12) → **Application** (Chrome) / **Storage** (Firefox) → **Cookies** →
   `https://adventofcode.com`, and copy the value of the `session` cookie.
3. Save it in the repo root: `echo '<value>' > .aoc-session` (git-ignored), or export `AOC_SESSION`.

The cookie lasts roughly a month, so this is once per season. If it expires the script says so and still
scaffolds the Day. Downloads are cached, never re-fetched, and never attempted before the puzzle unlocks.

Without a session, paste your input into `input/dayNN.txt` yourself. **Puzzle Inputs are never
committed**: Advent of Code asks that they aren't shared.

## Writing a Day

```cpp
Answer Day03::partOne(const Input &input) {
  long long total = 0;
  for (const auto &line : input.lines()) { /* ... */ }
  return total;                       // any integer or string
}
```

- `input.lines()`: every line
- `input.blocks()`: groups of lines separated by blank lines
- `input.text()`: the whole thing as one string
- `exampleMode`: `true` when running against Example Input, for puzzles whose constants differ (e.g. grid size)

Reusable helpers (`Pair`, `Grid`, `Orientation`, `Range`) live in `cpp/core/` under `aoc::core`.

## Building and running from the command line

All commands run from the repo root. There are two presets: **`release`** (optimised, use it for real
timings) and **`debug`** (debug symbols, faster to compile). Each builds into `build/<preset>/`.

```shell
# Configure: once per preset (re-run only if CMakePresets.json changes)
cmake --preset release

# Build: after every change
cmake --build --preset release

# Run
./build/release/aoc                 # highest registered Day, both parts, Puzzle Input
./build/release/aoc 3               # Day 3
./build/release/aoc 3 --example     # Day 3 against its Example Input (Example Mode on)
./build/release/aoc 3 --part 2      # Part Two only
./build/release/aoc --all           # every registered Day
./build/release/aoc --help          # all options
```

A typical loop while solving:

```shell
cmake --build --preset release && ./build/release/aoc 3 -e
```

Paths are resolved from the project root, so the binary works from any directory. Swap `release` for
`debug` (binary at `./build/debug/aoc`) when you want to attach a debugger.

### Testing

```shell
ctest --preset release
```

Tests run against Example Input only, so they pass on any machine (and in CI).

## Building and running in VSCode

**One-off setup**

1. Open the repo folder (`code .`).
2. Accept the prompt to install the recommended extensions: **CMake Tools**, **clangd** and **CodeLLDB**.
3. If CMake Tools asks for a configure preset, pick **Debug**. clangd starts giving completions once
   configuring finishes (it reads `compile_commands.json`, which CMake Tools copies to the repo root).

**Running a Day**

Open **Run and Debug** (Ctrl+Shift+D), choose a configuration from the dropdown, then press **F5**:

| Configuration | What it does |
|---|---|
| **Run Day** | Asks for the day number, then Puzzle or Example Input |
| **Run current Day** | Runs the Day whose `dayNN` folder the open file is in (open a file in `cpp/dayNN/` or `tests/dayNN/` first) |
| **Run all Days** | Runs every registered Day |

F5 builds first, then runs under the debugger, so breakpoints work. Output appears in the
**Debug Console**. F5 always uses the debug build, so use the CLI with the `release` preset for real
timings.

**Other shortcuts**

- **Ctrl+Shift+B**: build without running.
- **Testing panel** (flask icon): every googletest test, with run and debug buttons. Build once if it's empty.
- **Ctrl+Shift+P → "Tasks: Run Task" → "aoc: new day"**: runs the scaffold script for a day number.

## CLion

Open the folder; CLion imports the `debug` / `release` profiles from `CMakePresets.json`.

## Project layout

```
cpp/harness/   Day, Answer, Input, CLI: the plumbing
cpp/core/      reusable puzzle helpers
cpp/dayNN/     one folder per Day
tests/         googletest tests, mirroring cpp/
examples/      Example Inputs (committed)
input/         Puzzle Inputs (git-ignored)
scripts/       new-day.sh, set-year.sh
```

## Days

| Day | Part One | Part Two |
|---|---|---|
| [Day 1](https://adventofcode.com/2026/day/1) | | |
| [Day 2](https://adventofcode.com/2026/day/2) | | |
| [Day 3](https://adventofcode.com/2026/day/3) | | |
| [Day 4](https://adventofcode.com/2026/day/4) | | |
| [Day 5](https://adventofcode.com/2026/day/5) | | |
| [Day 6](https://adventofcode.com/2026/day/6) | | |
| [Day 7](https://adventofcode.com/2026/day/7) | | |
| [Day 8](https://adventofcode.com/2026/day/8) | | |
| [Day 9](https://adventofcode.com/2026/day/9) | | |
| [Day 10](https://adventofcode.com/2026/day/10) | | |
| [Day 11](https://adventofcode.com/2026/day/11) | | |
| [Day 12](https://adventofcode.com/2026/day/12) | | |
