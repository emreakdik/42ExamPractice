/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pandalaf <pandalaf@student.42wolfsburg.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/06 15:58:50 by pandalaf          #+#    #+#             */
/*   Updated: 2022/11/06 15:59:01 by pandalaf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <assert.h>
#include <stddef.h>
#include <string.h>

char **ft_split(char *str);

static void check(char *input, const char *const expected[])
{
    char **words = ft_split(input);
    size_t i = 0;

    assert(words != NULL && "expected a NULL-terminated array");
    while (expected[i] != NULL)
    {
        assert(words[i] != NULL && "missing word");
        assert(strcmp(words[i], expected[i]) == 0 && "wrong word");
        i++;
    }
    assert(words[i] == NULL && "extra word or missing NULL terminator");
    /* The subject does not specify how the words are allocated. */
}

int main(void)
{
    char empty[] = "";
    char whitespace[] = "\t \n \t";
    char single[] = "one";
    char mixed[] = "\talpha \t\tbeta\n\nalpha\tgamma \n";
    char plain[] = "three words apart";

    check(empty, (const char *[]) {NULL});
    check(whitespace, (const char *[]) {NULL});
    check(single, (const char *[]) {"one", NULL});
    check(mixed, (const char *[]) {"alpha", "beta", "alpha", "gamma", NULL});
    check(plain, (const char *[]) {"three", "words", "apart", NULL});
    return 0;
}
