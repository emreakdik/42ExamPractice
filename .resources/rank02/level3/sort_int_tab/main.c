#include <assert.h>
#include <limits.h>

void sort_int_tab(int *tab, unsigned int size);

int main(void)
{
    int values[] = {99, INT_MAX, 0, -3, 0, INT_MIN, 11, 77};
    const int expected[] = {99, INT_MIN, -3, 0, 0, 11, INT_MAX, 77};

    sort_int_tab(values + 1, 6);
    for (unsigned int i = 0; i < sizeof expected / sizeof expected[0]; i++)
        assert(values[i] == expected[i] && "sort the requested range and preserve duplicates");

    int singleton = -5;
    sort_int_tab(&singleton, 1);
    assert(singleton == -5 && "single-element array");

    int untouched[] = {2, 1};
    sort_int_tab(untouched, 0);
    assert(untouched[0] == 2 && untouched[1] == 1 && "zero-length range");
    return 0;
}
