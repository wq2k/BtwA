#!/bin/sh
# Run every tests/cases/*.btwa and compare stdout with <name>.expected.
# Optional sidecars: <name>.in (stdin), <name>.exit (default 0), <name>.stderr.
set -u

root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)

if [ -x "$root/btwa" ]; then
    interpreter="$root/btwa"
elif [ -x "$root/btwa.exe" ]; then
    interpreter="$root/btwa.exe"
else
    echo "error: btwa was not found; run 'make' first" >&2
    exit 1
fi

cases="$root/tests/cases"
tmp=$(mktemp -d "${TMPDIR:-/tmp}/btwa-tests.XXXXXX") || {
    echo "error: cannot create a temporary directory" >&2
    exit 1
}
trap 'rm -rf "$tmp"' EXIT HUP INT TERM

passed=0
failed=0
total=0

for source in "$cases"/*.btwa; do
    [ -f "$source" ] || continue
    total=$((total + 1))

    name=${source##*/}
    name=${name%.btwa}
    expected="$cases/$name.expected"
    expected_exit=0
    input=/dev/null

    if [ -f "$cases/$name.exit" ]; then
        IFS= read -r expected_exit < "$cases/$name.exit" || true
    fi
    if [ -f "$cases/$name.in" ]; then
        input="$cases/$name.in"
    fi

    out="$tmp/$name.out"
    err="$tmp/$name.err"

    if "$interpreter" "$source" < "$input" > "$out" 2> "$err"; then
        status=0
    else
        status=$?
    fi

    ok=1
    if [ ! -f "$expected" ]; then
        echo "FAIL $name: missing $name.expected" >&2
        ok=0
    elif ! cmp -s "$out" "$expected"; then
        echo "FAIL $name: stdout differs from $name.expected" >&2
        diff -u "$expected" "$out" >&2 2>/dev/null || true
        ok=0
    fi

    if [ "$status" -ne "$expected_exit" ]; then
        echo "FAIL $name: exit code $status, expected $expected_exit" >&2
        ok=0
    fi

    if [ -f "$cases/$name.stderr" ] &&
       ! cmp -s "$err" "$cases/$name.stderr"; then
        echo "FAIL $name: stderr differs from $name.stderr" >&2
        diff -u "$cases/$name.stderr" "$err" >&2 2>/dev/null || true
        ok=0
    fi

    if [ "$ok" -eq 1 ]; then
        echo "ok   $name"
        passed=$((passed + 1))
    else
        failed=$((failed + 1))
    fi
done

check_exit_one() {
    label=$1
    shift
    total=$((total + 1))
    out="$tmp/exit1.out"
    err="$tmp/exit1.err"

    if "$@" > "$out" 2> "$err"; then
        status=0
    else
        status=$?
    fi

    if [ "$status" -eq 1 ] && [ ! -s "$out" ] && [ -s "$err" ]; then
        echo "ok   $label"
        passed=$((passed + 1))
    else
        echo "FAIL $label: expected exit 1, empty stdout, and a message on stderr (got exit $status)" >&2
        failed=$((failed + 1))
    fi
}

check_exit_one "usage_no_arguments" "$interpreter"
check_exit_one "usage_extra_arguments" "$interpreter" "$cases/hello_world.btwa" extra
check_exit_one "unreadable_file" "$interpreter" "$cases/no_such_file.btwa"

echo "$passed passed, $failed failed, $total total"
[ "$failed" -eq 0 ]
