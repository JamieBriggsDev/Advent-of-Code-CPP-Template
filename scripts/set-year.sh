#!/usr/bin/env bash
# Sets the Advent of Code event year for this repo, e.g. after creating it from the template.
#
#   scripts/set-year.sh 2027
#
# Updates AOC_YEAR in CMakeLists.txt (the single source the code and new-day.sh read)
# and the year in README.md's title and puzzle links.
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

die() { echo "error: $*" >&2; exit 1; }

[[ $# -eq 1 && "$1" =~ ^[0-9]{4}$ ]] || die "usage: scripts/set-year.sh <year, e.g. 2027>"
new="$1"

old="$(sed -n 's/^set(AOC_YEAR \([0-9]\{4\}\)).*/\1/p' "$root/CMakeLists.txt")"
[[ -n "$old" ]] || die "couldn't find set(AOC_YEAR ...) in CMakeLists.txt"

if [[ "$old" == "$new" ]]; then
  echo "Year is already $new."
  exit 0
fi

sed -i.bak "s/^set(AOC_YEAR $old)/set(AOC_YEAR $new)/" "$root/CMakeLists.txt"
sed -i.bak \
  -e "s/^# Advent of Code $old\$/# Advent of Code $new/" \
  -e "s/\[Advent of Code $old\]/[Advent of Code $new]/g" \
  -e "s#adventofcode\.com/$old#adventofcode.com/$new#g" \
  "$root/README.md"
rm -f "$root/CMakeLists.txt.bak" "$root/README.md.bak"

echo "Year changed from $old to $new in CMakeLists.txt and README.md."
echo "Re-run 'cmake --preset release' (and 'cmake --preset debug' if you use it) to pick it up."
