#!/bin/bash
# The subject uses an unprototyped comparison callback, supported before C23.
exec bash ../../../main/test_rank02_function.sh ft_list_remove_if \
    -std=gnu17 -Wno-deprecated-non-prototype -I .
