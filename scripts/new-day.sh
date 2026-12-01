#!/usr/bin/env bash
# Scaffolds a new Day: solution, test, empty Example Input and (optionally) the Puzzle Input.
#
#   scripts/new-day.sh 3
#
# Puzzle Input download needs your adventofcode.com session cookie, either in the
# AOC_SESSION environment variable or in a git-ignored .aoc-session file at the repo root.
# Downloads are cached (never re-fetched) and never attempted before the puzzle unlocks.
set -euo pipefail

LAST_DAY=12

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

die() { echo "error: $*" >&2; exit 1; }

# The event year lives in CMakeLists.txt (set(AOC_YEAR ...)); change it with scripts/set-year.sh.
YEAR="$(sed -n 's/^set(AOC_YEAR \([0-9]\{4\}\)).*/\1/p' "$root/CMakeLists.txt")"
[[ -n "$YEAR" ]] || die "couldn't read AOC_YEAR from CMakeLists.txt"

[[ $# -eq 1 && "$1" =~ ^[0-9]+$ ]] || die "usage: scripts/new-day.sh <day 1-$LAST_DAY>"
day=$((10#$1))
(( day >= 1 && day <= LAST_DAY )) || die "day must be 1-$LAST_DAY, got $day"
nn=$(printf '%02d' "$day")

class="Day$nn"
src_dir="$root/cpp/day$nn"
test_dir="$root/tests/day$nn"
example_file="$root/examples/day$nn.txt"
input_file="$root/input/day$nn.txt"

[[ -e "$src_dir" ]] && die "cpp/day$nn already exists; refusing to overwrite"
[[ -e "$test_dir" ]] && die "tests/day$nn already exists; refusing to overwrite"

mkdir -p "$src_dir" "$test_dir" "$root/examples" "$root/input"

cat > "$src_dir/$class.h" <<EOF
#pragma once

#include "harness/Day.h"

namespace aoc {

  class $class final : public Day {
  public:
    Answer partOne(const Input &input) override;
    Answer partTwo(const Input &input) override;
  };

} // namespace aoc
EOF

cat > "$src_dir/$class.cpp" <<EOF
#include "day$nn/$class.h"

namespace aoc {

  Answer $class::partOne([[maybe_unused]] const Input &input) { return "TODO"; }

  Answer $class::partTwo([[maybe_unused]] const Input &input) { return "TODO"; }

  REGISTER_DAY($day, $class)

} // namespace aoc
EOF

cat > "$test_dir/${class}Tests.cpp" <<EOF
#include <gtest/gtest.h>

#include "day$nn/$class.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day$nn.txt (and examples/day$nn-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(${class}_Tests, PartOneExample) {
  GTEST_SKIP() << "Fill in the expected Part One answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  $class day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput($day, 1)), expected);
}

TEST(${class}_Tests, PartTwoExample) {
  GTEST_SKIP() << "Fill in the expected Part Two answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  $class day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput($day, 2)), expected);
}
EOF

[[ -e "$example_file" ]] || : > "$example_file"

echo "Created:"
echo "  cpp/day$nn/$class.h"
echo "  cpp/day$nn/$class.cpp"
echo "  tests/day$nn/${class}Tests.cpp"
echo "  examples/day$nn.txt  (paste the Example Input here)"

# ---- Optional Puzzle Input download ------------------------------------------------------

manual_hint="Paste your Puzzle Input from https://adventofcode.com/$YEAR/day/$day/input into input/day$nn.txt"

if [[ -s "$input_file" ]]; then
  echo "Puzzle Input already cached at input/day$nn.txt"
  exit 0
fi

session="${AOC_SESSION:-}"
if [[ -z "$session" && -f "$root/.aoc-session" ]]; then
  session="$(tr -d '[:space:]' < "$root/.aoc-session")"
fi
if [[ -z "$session" ]]; then
  echo "No session configured (AOC_SESSION or .aoc-session), skipping download."
  echo "$manual_hint"
  exit 0
fi

# Puzzles unlock at midnight US Eastern (UTC-5) = 05:00 UTC.
if unlock=$(date -u -d "$YEAR-12-$nn 05:00:00" +%s 2>/dev/null); then
  if (( $(date -u +%s) < unlock )); then
    echo "Day $day hasn't unlocked yet, skipping download. Re-run after it unlocks, or:"
    echo "$manual_hint"
    exit 0
  fi
fi

# AoC asks automated tools to identify themselves; default to this repo's public URL.
if [[ -z "${AOC_USER_AGENT:-}" ]]; then
  remote="$(git -C "$root" remote get-url origin 2>/dev/null || true)"
  remote="${remote%.git}"
  remote="${remote/git@github.com:/https://github.com/}"
  AOC_USER_AGENT="${remote:-advent-of-code-cpp} (scripts/new-day.sh)"
fi

# Pass the cookie via a temp header file so it never appears in the process list.
header_file="$(mktemp)"
tmp_input="$(mktemp)"
trap 'rm -f "$header_file" "$tmp_input"' EXIT
printf 'Cookie: session=%s\n' "$session" > "$header_file"

status=$(curl -sS -o "$tmp_input" -w '%{http_code}' \
  -A "$AOC_USER_AGENT" -H "@$header_file" \
  "https://adventofcode.com/$YEAR/day/$day/input") || status="curl-failed"

if [[ "$status" == "200" ]]; then
  mv "$tmp_input" "$input_file"
  echo "Downloaded Puzzle Input to input/day$nn.txt"
else
  echo "Download failed (HTTP $status). Your session cookie has probably expired:" >&2
  echo "copy a fresh 'session' cookie from adventofcode.com into .aoc-session." >&2
  echo "$manual_hint" >&2
fi
