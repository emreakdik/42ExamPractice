#include <assert.h>
#include <stdlib.h>
#include "ft_list.h"

static int compare_ints(void *a, void *b)
{
    return *(int *)a != *(int *)b;
}

static void check(int values[], size_t count, const int expected[], size_t remaining)
{
    int target = 7;
    t_list *head = NULL;
    t_list *node;

    while (count > 0)
    {
        node = malloc(sizeof *node);
        assert(node != NULL && "could not allocate a test node");
        node->data = &values[--count];
        node->next = head;
        head = node;
    }

    ft_list_remove_if(&head, &target, compare_ints);
    for (size_t i = 0; i < remaining; i++)
    {
        assert(head != NULL && "a non-matching node was removed");
        assert(*(int *)head->data == expected[i] && "wrong value or node order");
        node = head->next;
        free(head);
        head = node;
    }
    assert(head == NULL && "matching nodes were left in the list");
}

int main(void)
{
    int no_matches[] = {4, -2};
    int all_match[] = {7, 7, 7};
    int mixed[] = {7, 7, 4, 7, 7, -2, 7};

    check(NULL, 0, NULL, 0);
    check(no_matches, 2, no_matches, 2);
    check(all_match, 3, NULL, 0);
    check(mixed, 7, no_matches, 2);
    return 0;
}
