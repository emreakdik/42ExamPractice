#include <assert.h>
#include <limits.h>

void ft_swap(int *a, int *b);

int main(void)
{
    int a = INT_MIN;
    int b = INT_MAX;

    ft_swap(&a, &b);
    assert(a == INT_MAX && b == INT_MIN && "swap both values");
    ft_swap(&a, &b);
    assert(a == INT_MIN && b == INT_MAX && "swap them back");
    ft_swap(&a, &a);
    assert(a == INT_MIN && "swap a value with itself");
    return 0;
}
