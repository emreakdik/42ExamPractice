#!/usr/bin/env bats

setup() {
    repo_root="$(cd "$BATS_TEST_DIRNAME/.." && pwd)"
    practice="$BATS_TEST_TMPDIR/practice"
    mkdir -p "$practice/.resources/main"
    cp "$repo_root"/.resources/main/{colors,test_utils,test_rank02_function}.sh \
        "$practice/.resources/main/"
}

prepare_exercise() {
    local level=$1
    exercise=$2
    exercise_dir="$practice/.resources/rank02/$level/$exercise"
    submission="$practice/rendu/$exercise/$exercise.c"

    mkdir -p "$(dirname "$exercise_dir")" "$(dirname "$submission")"
    cp -R "$repo_root/.resources/rank02/$level/$exercise" "$exercise_dir"
    cp "$exercise_dir/$exercise.c" "$submission"
    if [ "$exercise" = ft_list_foreach ]; then
        cp "$exercise_dir/ft_list.h" "$(dirname "$submission")/"
    fi
}

run_tester() {
    cd "$exercise_dir" || return 1
    TERM=dumb bash tester.sh
}

@test "strengthened Rank 02 testers accept their reference solutions" {
    local spec
    for spec in level0/ft_swap level2/ft_list_size level3/ft_list_foreach \
        level3/ft_list_remove_if level3/ft_split level3/sort_int_tab level3/sort_list; do
        prepare_exercise "${spec%/*}" "${spec#*/}"
        run run_tester
        if [ "$status" -ne 0 ] || [ "$output" != SUCCESS ]; then
            printf '%s failed with status %s\n%s\n' "$spec" "$status" "$output"
            return 1
        fi
    done
}

@test "a missing or warning-producing submission fails the tester" {
    prepare_exercise level0 ft_swap
    rm "$submission"
    run run_tester
    [ "$status" -eq 1 ]
    [[ "$output" == *'missing rendu/ft_swap/ft_swap.c'* ]]
    [[ "$output" != *SUCCESS* ]]

    printf '%s\n' 'void ft_swap(int *a, int *b) {}' > "$submission"
    run run_tester
    [ "$status" -eq 1 ]
    [[ "$output" == *'does not compile cleanly'* ]]
    [[ "$output" != *SUCCESS* ]]
}

@test "ft_split rejects a NULL return for empty input" {
    prepare_exercise level3 ft_split
    sed '/num_words = count_words/i\    if (!*str) return NULL;' "$exercise_dir/ft_split.c" > "$submission"
    run run_tester
    [ "$status" -eq 1 ]
    [[ "$output" == *'expected a NULL-terminated array'* ]]
    [[ "$output" != *SUCCESS* ]]
}

@test "ft_list_remove_if rejects an implementation that leaves matches behind" {
    prepare_exercise level3 ft_list_remove_if
    cat > "$submission" <<'EOF'
#include "ft_list.h"

void ft_list_remove_if(t_list **list, void *ref, int (*cmp)())
{
    (void)list;
    (void)ref;
    (void)cmp;
}
EOF
    run run_tester
    [ "$status" -eq 1 ]
    [[ "$output" == *'matching nodes were left in the list'* ]]
    [[ "$output" != *SUCCESS* ]]
}
