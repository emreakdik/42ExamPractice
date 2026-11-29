#!/bin/bash
# Run from the exercise directory, as invoked by the practice shell.
source ../../../main/colors.sh
source ../../../main/test_utils.sh

exercise=$1
shift
student_source="../../../../rendu/$exercise/$exercise.c"
if [ ! -f "$student_source" ]; then
    printf '%sFAIL%s: missing rendu/%s/%s.c\n' "$RED$BOLD" "$RESET" "$exercise" "$exercise"
    exit 1
fi

test_dir=$(mktemp -d) || exit 1
trap 'rm -rf -- "$test_dir"' EXIT
trap 'exit 1' HUP INT TERM
ulimit -c 0

if ! strict_compile "$test_dir/check" "$@" "$student_source" main.c; then
    print_fail_compile
    exit 1
fi

if "$test_dir/check" > "$test_dir/stdout"; then
    if [ -s "$test_dir/stdout" ]; then
        printf '%sFAIL%s: %s should not print to stdout\n' "$RED$BOLD" "$RESET" "$exercise"
        exit 1
    fi
    printf '%sSUCCESS%s\n' "$GREEN$BOLD" "$RESET"
else
    printf '%sFAIL%s: %s test program exited with status %s\n' "$RED$BOLD" "$RESET" "$exercise" "$?"
    exit 1
fi
