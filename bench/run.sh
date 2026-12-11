#!/bin/sh
# The benchmarks of the generated code: each program of bench/programs/ in Koji and in C, built
# (kojic build; cc -O2), checked to print the same, and timed (the best of five runs). Prints each
# time and the ratio of Koji's to C's; the goal is 1.2 at most (doc/roadmap.md).
#
#     bench/run.sh [kojic] [program...]      (default: build/kojic, every program)
#
# The C programs use the C compiler of the system (CC, else cc), with -ffp-contract=off so that
# their floats are computed as Koji computes them (no fused multiply-add).
set -eu

cd "$(dirname "$0")/.."
kojic=build/kojic

if [ $# -gt 0 ] && [ -x "$1" ] && [ ! -d "$1" ]; then
    kojic=$1
    shift
fi

cc=${CC:-cc}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

if [ $# -gt 0 ]; then
    programs="$*"
else
    programs=$(for source in bench/programs/*.kj; do basename "$source" .kj; done)
fi

# The best time of five runs of a command, in seconds.
best() {
    fastest=""
    for _ in 1 2 3 4 5; do
        start=$(date +%s.%N)
        "$@" > /dev/null
        end=$(date +%s.%N)
        time=$(echo "$end - $start" | bc)
        if [ -z "$fastest" ] || [ "$(echo "$time < $fastest" | bc)" = 1 ]; then fastest=$time; fi
    done
    echo "$fastest"
}

printf '%-14s %9s %9s %7s\n' program koji c ratio
status=0

for name in $programs; do
    "$kojic" build "bench/programs/$name.kj" -o "$work/$name"
    "$cc" -O2 -ffp-contract=off -o "$work/$name-c" "bench/programs/$name.c" -lm -lpthread
    "$work/$name" > "$work/$name.koji"
    "$work/$name-c" > "$work/$name.c.out"

    if ! cmp -s "$work/$name.koji" "$work/$name.c.out"; then
        echo "$name: Koji and C print different things" >&2
        diff "$work/$name.koji" "$work/$name.c.out" >&2 || true
        status=1
        continue
    fi

    koji=$(best "$work/$name")
    c=$(best "$work/$name-c")
    printf '%-14s %8.3fs %8.3fs %6.2fx\n' "$name" "$koji" "$c" "$(echo "$koji / $c" | bc -l)"
done

exit $status
