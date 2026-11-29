#include <stdlib.h>
#include "ft_list.h"

void ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)())
{
    if (begin_list == NULL)
        return;

    while (*begin_list != NULL)
    {
        t_list *node = *begin_list;
        if (cmp(node->data, data_ref) == 0)
        {
            *begin_list = node->next;
            free(node);
        }
        else
            begin_list = &node->next;
    }
}
