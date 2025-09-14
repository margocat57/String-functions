#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "string_func.h"
#include "color_output.h"
#include "structures_consts.h"

void print_puts_tests(void)
{
    const char *tests_puts[] = {
        "",
        "Hello World",
        " multiple spaces ",
        "Line1\nLine2\tTabbed",
        "\0"};
    int tests_puts_len = sizeof(tests_puts) / sizeof(tests_puts[0]);

    for (int idx = 0; idx < tests_puts_len; idx++)
    {
        if (puts(tests_puts[idx]) != my_puts(tests_puts[idx]))
        {
            fprintf(stderr, RED("Результаты работы функции my_puts по сравнению с библиотечной не совпадают"));
        }
    }
}

void print_strchr_tests(void)
{
    char str1[] = "abc";
    char str2[] = "hello";
    char str3[] = "abc";
    char str4[] = "mississippi";
    char str5[] = "hello";
    char *tests_strchr[] = {
        str1,
        str2,
        str3,
        str4,
        str5};
    char strchr_char[] = {
        'a',
        'l',
        'd',
        's',
        '\0'};

    int tests_strchr_len = sizeof(tests_strchr) / sizeof(tests_strchr[0]);

    for (int idx = 0; idx < tests_strchr_len; idx++)
    {
        char *ideal = strchr(tests_strchr[idx], strchr_char[idx]);
        char *got = my_strchr(tests_strchr[idx], strchr_char[idx]);
        if ((ideal == NULL && got != NULL) || ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strchr по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s"), tests_strchr[idx]);
            fprintf(stderr, RED("И поиском в ней символа %c"), strchr_char[idx]);
            fprintf(stderr, RED("Функция нашла такой символ %s"), got);
            fprintf(stderr, RED("хотя правильный символ %s"), ideal);
        }
    }
}

void print_strlen_tests(void)
{
    const char *tests_strlen[] = {
        "",
        "Hello",
        "   ",
        "a\nb\tc",
        "fghjkjhgghjklkjhg..."};

    int tests_strlen_len = sizeof(tests_strlen) / sizeof(tests_strlen[0]);

    for (int idx = 0; idx < tests_strlen_len; idx++)
    {
        size_t ideal = strlen(tests_strlen[idx]);
        size_t got = my_strlen(tests_strlen[idx]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strlen по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s"), tests_strlen[idx]);
            fprintf(stderr, RED("Функция нашла длину %lu"), got);
            fprintf(stderr, RED("Хотя правильная длина %lu"), ideal);
        }
    }
}

void print_strcpy_tests(void)
{
    const char *tests_strcpy[] = {
        "hello",
        "",
        "1234",
        "cvbnmklkjhgfcvhjkl;lkjhgf"};

    char buffer[10] = {'\0'};

    int tests_strcpy_len = sizeof(tests_strcpy) / sizeof(tests_strcpy[0]);

    for (int idx = 0; idx < tests_strcpy_len; idx++)
    {
        char *ideal = strcpy(buffer, tests_strcpy[idx]);
        char *got = my_strcpy(buffer, tests_strcpy[idx]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strcpy по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s"), tests_strcpy[idx]);
            fprintf(stderr, RED("Результат работы функции %s"), got);
            fprintf(stderr, RED("Хотя должен быть %s"), ideal);
        }
    }
}

void print_strncpy_tests(void)
{
    const char *tests_strncpy[] = {
        "hi",
        "hello",
        "hello world",
        "hello",
        ""};

    int numbers_to_copy[] = {5, 5, 5, 0, 5};

    char buffer[10] = {'0'};

    int tests_strncpy_len = sizeof(tests_strncpy) / sizeof(tests_strncpy[0]);

    for (int idx = 0; idx < tests_strncpy_len; idx++)
    {
        char *ideal = strncpy(buffer, tests_strncpy[idx], numbers_to_copy[idx]);
        char *got = my_strncpy(buffer, tests_strncpy[idx], numbers_to_copy[idx]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strncpy по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s"), tests_strncpy[idx]);
            fprintf(stderr, RED("И следующим количеством символов %d"), numbers_to_copy[idx]);
            fprintf(stderr, RED("Результат работы функции %s"), got);
            fprintf(stderr, RED("Хотя должен быть %s"), ideal);
        }
    }
}

void print_strcat_tests(void)
{
    char test1_src[50] = "hello             ";
    char test1_append[] = " world";

    char test2_src[50] = "       ";
    char test2_append[] = "hello";

    char test3_src[50] = "hello";
    char test3_append[] = "";

    char test4_src[50] = "hi  ";
    char test4_append[] = "there";

    char *tests_strcat[] = {
        test1_src, test1_append,
        test2_src, test2_append,
        test3_src, test3_append,
        test4_src, test4_append};

    int tests_strcat_len = sizeof(tests_strcat) / sizeof(tests_strcat[0]);

    for (int idx = 0; idx < tests_strcat_len; idx += 2)
    {
        char *ideal = strcat(tests_strcat[idx], tests_strcat[idx + 1]);
        char *got = strCAT(tests_strcat[idx], tests_strcat[idx + 1]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strcat по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой, откуда копировать %s и куда копировать %s"), tests_strcat[idx], tests_strcat[idx + 1]);
            fprintf(stderr, RED("Результат работы функции %s"), got);
            fprintf(stderr, RED("Хотя должен быть %s"), ideal);
        }
    }
}

void print_strncat_tests(void)
{
    char test1_src[50] = "hello             ";
    char test1_append[] = " world";

    char test2_src[50] = "       ";
    char test2_append[] = "hello";

    char test3_src[50] = "hello";
    char test3_append[] = "";

    char test4_src[50] = "hi  ";
    char test4_append[] = "there";

    char *tests_strncat[] = {
        test1_src, test1_append,
        test2_src, test2_append,
        test3_src, test3_append,
        test4_src, test4_append};

    int numbers[] = {10, 10, 5, 5, 3, 3, 0, 0};

    int tests_strncat_len = sizeof(tests_strncat) / sizeof(tests_strncat[0]);

    for (int idx = 0; idx < tests_strncat_len; idx += 2)
    {
        char *ideal = strncat(tests_strncat[idx], tests_strncat[idx + 1], numbers[idx]);
        char *got = strnCAT(tests_strncat[idx], tests_strncat[idx + 1], numbers[idx]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strncat по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой, откуда копировать %s и куда копировать %s"), tests_strncat[idx], tests_strncat[idx + 1]);
            fprintf(stderr, RED("И следующим количеством символов %d"), numbers[idx]);
            fprintf(stderr, RED("Результат работы функции %s"), got);
            fprintf(stderr, RED("Хотя должен быть %s"), ideal);
        }
    }
}

void print_strdup_tests(void)
{
    const char *tests_strdup[] = {
        "hello",
        "",
        "Very long string...",
        "123456hbvcdfykl"};

    int tests_strdup_len = sizeof(tests_strdup) / sizeof(tests_strdup[0]);

    for (int idx = 0; idx < tests_strdup_len; idx++)
    {
        char *ideal = strdup(tests_strdup[idx]);
        char *got = my_strdup(tests_strdup[idx]);
        if (strcmp(ideal, got) != 0)
        {
            fprintf(stderr, RED("Результаты работы функции my_strdup по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s"), tests_strdup[idx]);
            fprintf(stderr, RED("Результат работы функции %s"), got);
            fprintf(stderr, RED("Хотя должен быть %s"), ideal);
        }
        free(got);
        free(ideal);
    }
}

void print_strstr_tests(void)
{
    char str1_s1[] = "hello world";
    char str1_s2[] = "hello";
    char str2_s1[] = "hello world";
    char str2_s2[] = "w";
    char str3_s1[] = "hello";
    char str3_s2[] = "xyz";
    char str4_s1[] = "Petelo";
    char str4_s2[] = "el";
    char str5_s1[] = "test";
    char str5_s2[] = "test";
    char str6_s1[] = "abababc";
    char str6_s2[] = "ab";
    char *tests_strstr[] = {
        str1_s1, str1_s2,
        str2_s1, str2_s2,
        str3_s1, str3_s2,
        str4_s1, str4_s2,
        str5_s1, str5_s2,
        str6_s1, str6_s2};

    int tests_strstr_len = sizeof(tests_strstr) / sizeof(tests_strstr[0]);

    for (int idx = 0; idx < tests_strstr_len; idx += 2)
    {
        char *ideal = strstr(tests_strstr[idx], tests_strstr[idx + 1]);
        const char *got = my_strstr(tests_strstr[idx], tests_strstr[idx + 1]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strstr по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s и подстрокой %s"), tests_strstr[idx], tests_strstr[idx + 1]);
            fprintf(stderr, RED("Результат работы функции %s"), got);
            fprintf(stderr, RED("Хотя должен быть %s"), ideal);
        }
    }
}

void print_atoi_tests(void)
{
    const char *tests_atoi[] = {
        "123",
        "-456",
        " s  789",
        "123abc",
        "",
        "-0",
        "------15",
        "++15",
        "+15",
        "+-15",
        "-+15",
        "-+-15",
        "+-+15"};

    int tests_atoi_len = sizeof(tests_atoi) / sizeof(tests_atoi[0]);

    for (int idx = 0; idx < tests_atoi_len; idx++)
    {
        int ideal = atoi(tests_atoi[idx]);
        int got = my_atoi(tests_atoi[idx]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_atoi по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s"), tests_atoi[idx]);
            fprintf(stderr, RED("Результат работы функции %d"), got);
            fprintf(stderr, RED("Хотя должен быть %d"), ideal);
        }
    }
}

void print_strspn_tests(void)
{
    const char *tests_strspn[] = {
        "abc123", "abc",
        "aabbcc123", "abc",
        "123abc", "abc",
        "abc", "cba",
        "", "abc",
        "abc", "",
        "   abc", " \t",
        "abc", "xyz"};

    int tests_strspn_len = sizeof(tests_strspn) / sizeof(tests_strspn[0]);

    for (int idx = 0; idx < tests_strspn_len; idx += 2)
    {
        size_t ideal = strspn(tests_strspn[idx], tests_strspn[idx + 1]);
        size_t got = my_strspn(tests_strspn[idx], tests_strspn[idx + 1]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strspn по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s и подстрокой %s"), tests_strspn[idx], tests_strspn[idx + 1]);
            fprintf(stderr, RED("Результат работы функции %lu"), got);
            fprintf(stderr, RED("Хотя должен быть %lu"), ideal);
        }
    }
}

void print_fgets_tests(void)
{
    FILE *fptr = fopen("report.txt", "r");
    char buffer[40] = {'\0'};
    char *got = my_fgets(buffer, 3, fptr);

    FILE *fptr2 = fopen("report.txt", "r");
    char buffer2[40] = {'\0'};
    char *ideal = fgets(buffer2, 3, fptr2);

    if (strcmp(got, ideal) != 0)
    {
        fprintf(stderr, RED("Результаты работы функции my_fgets по сравнению с библиотечной не совпадают"));
        fprintf(stderr, RED("Результат работы функции %s"), got);
        fprintf(stderr, RED("Хотя должен быть %s"), ideal);
    }
    fclose(fptr);
    fclose(fptr2);
}

void print_strcspn_tests(void)
{
    const char *tests_strcspn[] = {
        "hello world", " \t\n",
        "abc123", "123",
        "vghjkbnm", "!@#",
        "!!!abc", "!",
        "abc!!!", "!",
        "abc;def,ghi", ";,"};

    int tests_strcspn_len = sizeof(tests_strcspn) / sizeof(tests_strcspn[0]);

    for (int idx = 0; idx < tests_strcspn_len; idx += 2)
    {
        size_t ideal = strcspn(tests_strcspn[idx], tests_strcspn[idx + 1]);
        size_t got = my_strcspn(tests_strcspn[idx], tests_strcspn[idx + 1]);
        if (ideal != got)
        {
            fprintf(stderr, RED("Результаты работы функции my_strcspn по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s и подстрокой %s"), tests_strcspn[idx], tests_strcspn[idx + 1]);
            fprintf(stderr, RED("Результат работы функции %lu"), got);
            fprintf(stderr, RED("Хотя должен быть %lu"), ideal);
        }
    }
}

void print_strtok_tests(void)
{
    char test1_1_str[] = "hello,world";
    char test1_2_str[] = "hello,world";
    char test1_delim[] = ",";

    char test2_1_str[] = "pello,porld,k";
    char test2_2_str[] = "pello,porld,k";
    char test2_delim[] = ",";

    char test3_1_str[] = "!!!abc!a!";
    char test3_2_str[] = "!!!abc!a!";
    char test3_delim[] = "!";

    char *tests_strtok[] = {
        test1_1_str, test1_2_str, test1_delim,
        test2_1_str, test2_2_str, test2_delim,
        test3_1_str, test3_2_str, test3_delim};

    int tests_strtok_len = sizeof(tests_strtok) / sizeof(tests_strtok[0]);

    for (int idx = 0; idx < tests_strtok_len; idx += 3)
    {
        char *got = my_strtok(tests_strtok[idx], tests_strtok[idx + 2]);
        char *ideal = strtok(tests_strtok[idx + 1], tests_strtok[idx + 2]);
        if ((ideal == NULL && got != NULL) ||
            (ideal != NULL && got == NULL) ||
            ((ideal != NULL && got != NULL) && strcmp(ideal, got) != 0))
        {
            fprintf(stderr, RED("Результаты работы функции my_strtok по сравнению с библиотечной не совпадают"));
            if (tests_strtok[idx] != NULL)
                fprintf(stderr, RED("Не прошел тест со строкой %s и подстрокой %s"), tests_strtok[idx], tests_strtok[idx + 2]);
            fprintf(stderr, RED("Результат работы функции %s"), got);
            fprintf(stderr, RED("Хотя должен быть %s"), ideal);
        }
        while (ideal != NULL || got != NULL)
        {
            got = my_strtok(NULL, tests_strtok[idx + 2]);
            ideal = strtok(NULL, tests_strtok[idx + 2]);
            if ((ideal == NULL && got != NULL) ||
                (ideal != NULL && got == NULL) ||
                ((ideal != NULL && got != NULL) && strcmp(ideal, got) != 0))
            {
                fprintf(stderr, RED("Результаты работы функции my_strtok по сравнению с библиотечной не совпадают"));
                if (tests_strtok[idx] != NULL)
                    fprintf(stderr, RED("Не прошел тест со строкой %s и подстрокой %s"), tests_strtok[idx], tests_strtok[idx + 1]);
                fprintf(stderr, RED("Результат работы функции %s"), got);
                fprintf(stderr, RED("Хотя должен быть %s"), ideal);
            }
        }
    }
}

void print_getline_tests(void)
{
    FILE *fptr1 = fopen("getline1.txt", "r");
    FILE *fptr2 = fopen("getline2.txt", "r");
    FILE *fptr3 = fopen("getline3.txt", "r");

    char *buf1 = (char *)calloc(100, sizeof(char));
    char *buf2 = (char *)calloc(5, sizeof(char));
    char *buf3 = NULL;

    size_t len1 = 100;
    size_t len2 = 5;
    size_t len3 = 4;

    ssize_t read1_got = my_getline(&buf1, &len1, fptr1);
    ssize_t read2_got = my_getline(&buf2, &len2, fptr2);
    ssize_t read3_got = my_getline(&buf3, &len3, fptr3);

    FILE *fptr4 = fopen("getline4.txt", "r");
    FILE *fptr5 = fopen("getline5.txt", "r");
    FILE *fptr6 = fopen("getline6.txt", "r");

    char *buf4 = (char *)calloc(100, sizeof(char));
    char *buf5 = (char *)calloc(5, sizeof(char));
    char *buf6 = NULL;

    size_t len4 = 100;
    size_t len5 = 5;
    size_t len6 = 4;

    ssize_t read4_got = my_getline(&buf4, &len4, fptr4);
    ssize_t read5_got = my_getline(&buf5, &len5, fptr5);
    ssize_t read6_got = my_getline(&buf6, &len6, fptr6);

    ssize_t res[] = {
        read1_got, read4_got,
        read2_got, read5_got,
        read3_got, read6_got};
    int len_res = sizeof(res) / sizeof(res[0]);

    for (int idx = 0; idx < len_res; idx += 2)
    {
        if (res[idx] != res[idx + 1])
        {
            fprintf(stderr, RED("Результаты работы функции my_getline по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Результат работы функции %lu"), res[idx]);
            fprintf(stderr, RED("Хотя должен быть %lu"), res[idx + 1]);
        }
    }

    free(buf1);
    free(buf2);
    free(buf3);
    free(buf4);
    free(buf5);
    free(buf6);
    fclose(fptr1);
    fclose(fptr2);
    fclose(fptr3);
    fclose(fptr4);
    fclose(fptr5);
    fclose(fptr6);
}

void print_strstr_mur_symb_tests(void)
{
    const unsigned char str1_s1[] = "hello world";
    const unsigned char str1_s2[] = "hello";
    const unsigned char str2_s1[] = "hello world";
    const unsigned char str2_s2[] = "w";
    const unsigned char str3_s1[] = "hello";
    const unsigned char str3_s2[] = "xyz";
    const unsigned char str4_s1[] = "Petelo";
    const unsigned char str4_s2[] = "el";
    const unsigned char str5_s1[] = "test";
    const unsigned char str5_s2[] = "test";
    const unsigned char str6_s1[] = "abababc";
    const unsigned char str6_s2[] = "ab";

    char str11_s1[] = "hello world";
    char str11_s2[] = "hello";
    char str12_s1[] = "hello world";
    char str12_s2[] = "w";
    char str13_s1[] = "hello";
    char str13_s2[] = "xyz";
    char str14_s1[] = "Petelo";
    char str14_s2[] = "el";
    char str15_s1[] = "test";
    char str15_s2[] = "test";
    char str16_s1[] = "abababc";
    char str16_s2[] = "ab";

    const unsigned char *tests_strstr1[] = {
        str1_s1, str1_s2,
        str2_s1, str2_s2,
        str3_s1, str3_s2,
        str4_s1, str4_s2,
        str5_s1, str5_s2,
        str6_s1, str6_s2};

    char *tests_strstr2[] = {
        str11_s1, str11_s2,
        str12_s1, str12_s2,
        str13_s1, str13_s2,
        str14_s1, str14_s2,
        str15_s1, str15_s2,
        str16_s1, str16_s2};

    int tests_strstr_len = sizeof(tests_strstr1) / sizeof(tests_strstr1[0]);

    for (int idx = 0; idx < tests_strstr_len; idx += 2)
    {
        char *ideal = strstr(tests_strstr2[idx], tests_strstr2[idx + 1]);
        const unsigned char *got = strstr_MUR_symb(tests_strstr1[idx], tests_strstr1[idx + 1]);
        if ((ideal == NULL && got != NULL) ||
            (ideal != NULL && got == NULL) ||
            ((ideal != NULL && got != NULL) && strcmp(ideal, (char *)got) != 0))
        {
            fprintf(stderr, RED("Результаты работы функции my_strstr по сравнению с библиотечной не совпадают"));
            fprintf(stderr, RED("Не прошел тест со строкой %s и подстрокой %s"), tests_strstr1[idx], tests_strstr1[idx + 1]);
            fprintf(stderr, RED("Результат работы функции %s"), got);
            fprintf(stderr, RED("Хотя должен быть %s"), ideal);
        }
    }
}

void test_triangle(void)
{
    int test_data1[] = {
        1,
        2, 3,
        4, 5, 6,
        7, 8, 9, 10,
        11, 12, 13, 14, 15};
    int y_0 = 5;
    int x_0 = 2;
    triangle tr1 = {
        .data = (int *)test_data1,
        .x = x_0,
        .y = y_0};
    printf("data[%d] = %d\n", 12, test_data1[12]);
    printf("data[%d][%d] = %d\n", 5, 2, triangle_x_y(&tr1));
    fill_triangle_x_y(&tr1, 130);
    y_0 = 4;
    x_0 = 4;
    tr1.x = x_0;
    tr1.y = y_0;
    printf("data[%d][%d] = %d\n", 5, 2, triangle_x_y(&tr1));
    printf("%d\n", triangle_x_y(&tr1));
    print_triangle(&tr1, sizeof(test_data1) / sizeof(*test_data1));
}

void test_romb(void)
{
    int test_data1[] = {
        0,
        1, 2, 3,
        4, 5, 6, 7, 8,
        9, 10, 11, 12, 13, 14, 15,
        16, 17, 18, 19, 20,
        21, 22, 23,
        24};
    int len_data1 = sizeof(test_data1) / sizeof(test_data1[0]);
    int x_0 = 2;
    int y_0 = 3;
    romb r1 = {.data = (int *)test_data1, .x = x_0, .y = y_0, .size = len_data1};

    printf("data1[%d] = %d\n", 11, test_data1[11]);
    printf("data1[%d][%d] = %d\n", y_0, x_0, *ptr_romb_x_y(&r1));
    fill_romb_x_y(&r1, 110);
    printf("data1[%d][%d] = %d\n", y_0, x_0, *ptr_romb_x_y(&r1));

    y_0 = 4;
    x_0 = 2;
    r1.x = x_0;
    r1.y = y_0;
    printf("data1[%d][%d] = %d\n", y_0, x_0, *ptr_romb_x_y(&r1));
    fill_romb_x_y(&r1, 180);
    printf("data1[%d][%d] = %d\n", y_0, x_0, *ptr_romb_x_y(&r1));

    print_romb_x_y(&r1);
    // printf("max = %d\n", max_romb_x_y((int *)test_data1, len_data1));

    int test_data2[] = {
        0, 1,
        2, 3, 4, 5,
        6, 7, 8, 9, 10, 11,
        12, 13, 14, 15, 16, 17,
        18, 19, 20, 21,
        22, 23};
    int len_data2 = sizeof(test_data2) / sizeof(test_data2[0]);

    int x_1 = 4;
    int y_1 = 2;
    romb r2 = {.data = (int *)test_data2, .x = x_1, .y = y_1, .size = len_data2};
    printf("data2[%d] = %d\n", 10, test_data2[10]);
    printf("data2[%d][%d] = %d\n", y_1, x_1, *ptr_romb_x_y(&r2));
    fill_romb_x_y(&r2, 100);
    printf("data2[%d][%d] = %d\n", y_1, x_1, *ptr_romb_x_y(&r2));

    x_1 = 2;
    y_1 = 4;
    r2.x = x_1;
    r2.y = y_1;
    printf("data2[%d][%d] = %d\n", y_1, x_1, *ptr_romb_x_y(&r2));
    fill_romb_x_y(&r2, 200);
    printf("data2[%d][%d] = %d\n", y_1, x_1, *ptr_romb_x_y(&r2));

    print_romb_x_y(&r2);
    // printf("max = %d\n", max_romb_x_y((int *)test_data2, len_data2));
}