#include <assert.h>
#include <stddef.h>
#include "ft_list.h"

int ft_list_size(t_list *begin_list);

int main(void)
{
    int value = 42;
    t_list tail = {NULL, &value};
    t_list middle = {&tail, NULL};
    t_list head = {&middle, &value};

    assert(ft_list_size(NULL) == 0 && "empty list");
    assert(ft_list_size(&tail) == 1 && "single node");
    assert(ft_list_size(&middle) == 2 && "count a node with a NULL payload");
    assert(ft_list_size(&head) == 3 && "count repeated payloads separately");
    return 0;
}
