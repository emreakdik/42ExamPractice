#include <assert.h>
#include <stddef.h>
#include "ft_list.h"

static void *visited[3];
static size_t count;

static void record(void *data)
{
    assert(count < sizeof visited / sizeof visited[0] && "too many callback calls");
    visited[count++] = data;
}

int main(void)
{
    int first = 42;
    int last = 42;
    t_list tail = {NULL, &last};
    t_list middle = {&tail, &first};
    t_list head = {&middle, &first};

    ft_list_foreach(NULL, record);
    assert(count == 0 && "no callback for an empty list");

    ft_list_foreach(&tail, record);
    assert(count == 1 && visited[0] == &last && "callback for a single node");

    count = 0;
    ft_list_foreach(&head, record);
    assert(count == 3 && "one callback per node");
    assert(visited[0] == &first && visited[1] == &first && visited[2] == &last
        && "callback receives each data pointer in order");
    return 0;
}
