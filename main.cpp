#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <limits.h>
#include <math.h>
#include "tests.h"

#include <string.h>
#include <limits.h>

// ./string
int main()
{
    setlocale(LC_ALL, "Rus");

    print_puts_tests();

    print_strchr_tests();

    print_strlen_tests();

    print_strcpy_tests();

    print_strncpy_tests();

    print_strcat_tests();

    print_strncat_tests();

    print_strdup_tests();

    print_strstr_tests();

    print_atoi_tests();

    print_strspn_tests();

    print_strcspn_tests();

    print_strtok_tests();

    print_getline_tests();

    print_fgets_tests();

    print_strstr_mur_symb_tests();

    test_triangle();

    test_romb();

    return 0;
}
