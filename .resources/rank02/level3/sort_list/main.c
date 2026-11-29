#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include "list.h"

static int ascending(int a, int b)
{
    return a <= b;
}

static int descending(int a, int b)
{
    return a >= b ? -1 : 0;
}

static void check(const t_list *node, const int expected[], size_t count)
{
    for (size_t i = 0; i < count; i++)
    {
        assert(node != NULL && "sorting dropped a node");
        assert(node->data == expected[i] && "incorrect order or value");
        node = node->next;
    }
    assert(node == NULL && "sorting added nodes or created a cycle");
}

int main(void)
{
    t_list nodes[5] = {
        {8, &nodes[1]}, {INT_MIN, &nodes[2]}, {INT_MAX, &nodes[3]},
        {8, &nodes[4]}, {-1, NULL}
    };
    const int asc[] = {INT_MIN, -1, 8, 8, INT_MAX};
    const int desc[] = {INT_MAX, 8, 8, -1, INT_MIN};
    t_list single = {42, NULL};

    t_list *head = sort_list(nodes, ascending);
    check(head, asc, sizeof asc / sizeof asc[0]);
    head = sort_list(head, descending);
    check(head, desc, sizeof desc / sizeof desc[0]);

    check(sort_list(&single, ascending), (const int[]) {42}, 1);
    assert(sort_list(NULL, ascending) == NULL && "empty list");
    return 0;
}
