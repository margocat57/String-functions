#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <limits.h>
#include <math.h>
#include "color_output.h"
#include "structures_consts.h"

int my_puts(const char *str)
{
    assert(str != NULL);

    while (*str != '\0')
    {
        putchar(*str);
        str++;
        if (*str < 0)
        {
            return EOF;
        }
    }
    putchar('\n');
    return '\n';
}

char *my_strchr(const char *str, int ch)
{
    assert(str != NULL);

    while (*str != '\0')
    {
        if (*str == ch)
        {
            return (char *)str;
        }
        str++;
    }

    if (*str == '\0' && ch == '\0')
    {
        return (char *)str;
    }
    return NULL;
}

size_t my_strlen(const char *str)
{
    assert(str != NULL);

    size_t one_char = sizeof(char);
    size_t bytes = 0;
    while (*str != '\0')
    {
        bytes += one_char;
        str++;
    }
    return bytes;
}

char *my_strncpy(char *dest, const char *src, size_t count)
{
    assert(dest != NULL);
    assert(src != NULL);

    char *start = dest;
    size_t number_of_elem = 0;
    while (*src != '\0' && number_of_elem < count)
    {
        *dest = *src;
        dest++;
        src++;
        number_of_elem++;
    }
    *dest = '\0';
    return start;
}

char *my_strcpy(char *dst, const char *src)
{
    return my_strncpy(dst, src, SIZE_MAX);
}

char *strnCAT(char *dest, const char *src, size_t count)
{
    assert(dest != NULL);
    assert(src != NULL);

    char *start = dest;
    dest += my_strlen(dest);
    size_t num_of_elem = 0;
    while (*src != '\0' && num_of_elem < count)
    {
        *dest = *src;
        src++;
        dest++;
        num_of_elem++;
    }
    *dest = '\0';
    return start;
}

char *strCAT(char *dest, const char *src)
{
    return strnCAT(dest, src, SIZE_MAX);
}

char *my_strdup(const char *str)
{
    assert(str != NULL);

    char *dublicate = (char *)malloc(my_strlen(str) + 1);
    assert(dublicate != NULL);

    my_strcpy(dublicate, str);
    char *start = dublicate;
    dublicate += my_strlen(dublicate);
    *dublicate = '\0';

    return start;
}

char *my_fgets(char *str, int num, FILE *stream)
{
    assert(str != NULL);
    assert(stream != NULL);
    char ch = 'o';
    int count = 0;
    char *start = str;
    if (num < 1)
    {
        return NULL;
    }
    while ((ch = fgetc(stream)) != EOF && count < num - 1)
    {
        if (ch != '\n')
        {
            *str = ch;
            str++;
        }
        else
        {
            str++;
            *str = '\n';
            str++;
        }
        count++;
    }
    if (count == 0)
    {
        return NULL;
    }
    str++;
    *str = '\0';
    return start;
}

ssize_t my_getline(char **line_ptr, size_t *n, FILE *stream)
{
    size_t const SIZE_BUFFER = 64;
    assert(stream != NULL);
    assert(n != NULL);
    char *line_ptr_old = *line_ptr;
    // для n: иначе мы по адресу NULL будем записывать какое-то значение
    // либо поменяем адрес а он не сохранится потому что мы не возвращаем указатель

    if (*line_ptr == NULL)
    {
        if (*n == 0)
        {
            *n = 64;
        }
        *line_ptr = (char *)calloc(*n, sizeof(char));
        if (*line_ptr == NULL)
        {
            printf("Ошибка выделения памяти");
            return -1;
        }
    }

    char ch = '\0';
    ssize_t num_of_symb_read = 0;

    while ((ch = fgetc(stream)) != EOF)
    {
        if (ch != '\n')
        {
            (*line_ptr)[num_of_symb_read] = ch;
            num_of_symb_read++;
        }
        else
        {
            break;
        }

        /*
        Теперь почему я сделала так: если для каждого нового символа после его чтения
        проверять, влезет ли он в буффер, то может получиться, что мы считаем символ, сдвинув
        файловый указатель на 1, но реаллок не выделит память, тогда мы потеряем символ для последующей
        работы с файлом.
        */
        // если на вышесказанное забить то можем проверять и до
        if (num_of_symb_read + 1 >= *n)
        {
            *n = *n * 2;
            char *new_arr = (char *)realloc(*line_ptr, *n * sizeof(char));
            if (new_arr == NULL)
            {
                // Утечка памяти!!! TODO:
                if (line_ptr_old != *line_ptr)
                {
                    free(*line_ptr);
                }
                printf("Ошибка выделения памяти");
                return -1;
            }
            *line_ptr = new_arr;
        }
    }
    (*line_ptr)[num_of_symb_read] = '\0';
    return num_of_symb_read;
}

// работает очень похоже на strncmp() только здесь возвращает указатель
// на первое вхождение *str2 в *str1
// а не индекс вхождения
const char *compare_by_symbols(const char *str1, const char *str2, int count)
{
    assert(str1 != NULL);
    assert(str2 != NULL);

    int res = 1;
    const char *ptr1 = str1;
    for (int idx = 0; idx < count; idx++)
    {
        res *= ((*ptr1) == (str2[idx]));
        ptr1++;
    }
    if (res == 1)
    {
        return str1;
    }
    return NULL;
}

const char *my_strstr(const char *str1, const char *str2)
{
    assert(str1 != NULL);
    assert(str2 != NULL);

    int symbols_str2 = my_strlen(str2);
    int res = 0;
    while (*str1 != '\0')
    {
        if (*str1 == *str2)
        {
            const char *is_equal = compare_by_symbols(str1, str2, symbols_str2);
            if (is_equal != NULL)
            {
                return is_equal;
            }
        }
        str1++;
    }
    return NULL;
}

size_t my_strspn(const char *str, const char *accept)
{
    assert(str != NULL);
    assert(accept != NULL);

    size_t str_idx = 0;
    while (str[str_idx] != '\0')
    {
        const char *elem_ptr = my_strchr(accept, str[str_idx]);

        if (elem_ptr == NULL)
        {
            return str_idx;
        }
        str_idx++;
    }
    return str_idx;
}

size_t my_strcspn(const char *string1, const char *string2)
{
    assert(string1 != NULL);
    assert(string2 != NULL);

    size_t count = 0;
    size_t len2 = strlen(string2);
    while (string1[count] != '\0')
    {
        for (int i = 0; i < len2; i++)
        {
            if (string1[count] == string2[i])
            {
                return count;
            }
        }
        count++;
    }
    return count;
}

char *my_strtok(char *str, const char *delim)
{
    assert(delim != NULL);

    static char *buffer = NULL;
    if (str != NULL)
    {
        buffer = str;
    };

    buffer += strspn(buffer, delim);
    if (*buffer == '\0')
    {
        return NULL;
    }
    char *buffer_start = buffer;
    size_t end = strcspn(buffer, delim);

    buffer += end;

    if (*buffer != '\0')
    {
        *buffer = '\0';
        buffer++;
    }

    return buffer_start;
}

int my_atoi(const char *str)
{
    const char *symbols = "0123456789";
    size_t len_str = strlen(str);

    int value = 0;
    bool is_minus = false;
    bool is_sign_plus_in_string = false;

    for (int str_idx = 0; str_idx < len_str; str_idx++)
    {
        const char *digit_ptr = my_strchr(symbols, str[str_idx]);
        if (str[str_idx] == '-' && !is_minus && !is_sign_plus_in_string)
        {
            is_minus = true;
        }
        else if (str[str_idx] == '+' && !is_sign_plus_in_string && !is_minus)
        {
            is_sign_plus_in_string = true;
        }
        else if (digit_ptr != NULL)
        {
            value *= 10;
            value += *digit_ptr - '0';
        }
        else
        {
            break;
        }
    }
    if (is_minus)
    {
        return (-1) * value;
    }
    return value;
}

const unsigned char *strstr_MUR_symb(const unsigned char *string, const unsigned char *substring)
{
    assert(string != NULL);
    assert(substring != NULL);
    size_t len_str = strlen((const char *)string);
    size_t len_sub_str = strlen((const char *)substring);
    assert(len_str >= len_sub_str);

    // создаем массив для хранения посоледних вхождений символов
    ssize_t last_occ_symb[UCHAR_MAX + 1] = {};

    // сначала заполняем его -1
    for (size_t idx = 0; idx < UCHAR_MAX + 1; idx++)
    {
        last_occ_symb[idx] = -1;
    }
    // потом заполняем его последним вхождением элементов substring
    // причем индекс каждого элемента substring - его ASCII код
    for (size_t elem = 0; elem < len_sub_str; elem++)
    {
        last_occ_symb[substring[elem]] = elem;
    }

    // далее проверяем основную строку
    for (size_t idx = 0; idx <= len_str - len_sub_str;)
    {
        // создаем переменную для проверки подстроки и строки справа налево
        size_t idx_from_end = len_sub_str - 1;
        // проверяем поэлементно каждый элемент подстроки и если дошли до конца
        // возвращаем указатель на первое вхождение подстроки в строку
        for (; string[idx + idx_from_end] == substring[idx_from_end]; idx_from_end--)
        {
            if (!idx_from_end)
            {
                return string + idx;
            }
        }
        // иначе увеличиваем индекс элемента, которым закончится проверка в след итерации цикла
        idx += idx_from_end - last_occ_symb[string[idx + idx_from_end]];
    }
    return NULL;
}

// getter
int triangle_x_y(triangle *tr)
{
    assert(tr != NULL);
    if (tr->x < tr->y)
    {
        return *(int *)((size_t)tr->data + (tr->y * (tr->y + 1) / 2 - 1 - (tr->y - 1 - tr->x)) * sizeof(int));
        // *(data + y * (y + 1) / 2 - 1 - (y - 1 - x))
    }
    else
    {
        fprintf(stderr, RED("Ошибка - обращение к несуществующему элементу массива"));
        return -1;
    }
}

// setter
void fill_triangle_x_y(triangle *tr, int arg)
{
    assert(tr != NULL);
    if (tr->x < tr->y)
    {
        *(tr->data + tr->y * (tr->y + 1) / 2 - 1 - (tr->y - 1 - tr->x)) = arg;
    }
    else
    {
        fprintf(stderr, RED("Ошибка - обращение к несуществующему элементу массива"));
    }
}

void print_triangle(triangle *tr, int size)
{
    // y^2 + y - 2*size = 0
    int y_max = (-1 + sqrt(1 + 8 * size)) / 2;
    tr->y = 1;
    tr->x = 0;

    while (tr->y <= y_max)
    {
        tr->x = 0;
        while (tr->x < tr->y)
        {
            printf("[%d][%d] = %d\t", tr->y, tr->x, triangle_x_y(tr));
            (tr->x)++;
        }
        printf("\n");
        (tr->y)++;
    }
}

// важное условие - гарантируется, что массив можно представить в виде ромба n * n

int find_max_x_romb(int num_of_elem)
{
    int sum = 0;
    int start_size = 1;
    if (num_of_elem % 2 == 0)
    {
        start_size = 2;
    }
    for (int i = start_size;; i += 2)
    {
        if (sum + i < num_of_elem)
        {
            sum += i;
            sum *= 2;
        }
        else
        {
            if (num_of_elem % 2 == 0)
            {
                return i - 2;
            }
            return i;
        }
    }
}

int *ptr_romb_x_y(romb *romb1)
{
    assert(romb1 != NULL);
    int max_len_string_romb = find_max_x_romb(romb1->size);
    int y_max = max_len_string_romb - 1;

    if (romb1->size % 2 != 0)
    {
        assert(romb1->y >= 0.5 * romb1->x && romb1->y <= y_max - 0.5 * romb1->x);
        if ((romb1->y + 1) * (romb1->y + 1) - (2 * romb1->y - romb1->x) < (romb1->size / 2 + max_len_string_romb / 2))
        {
            return romb1->data + (romb1->y + 1) * (romb1->y + 1) - 1 - (2 * romb1->y - romb1->x);
        }
        return romb1->data + romb1->size - 1 - (((y_max - romb1->y) + 1) * ((y_max - romb1->y) + 1) - 1 - romb1->x);
    }
    else if (romb1->size % 2 == 0)
    {
        assert(romb1->x <= 2 * romb1->y + 1 && romb1->y <= y_max + 0.5 - 0.5 * romb1->x);
        if ((romb1->y + 1) * (romb1->y + 2) - 1 - (2 * romb1->y + 1 - romb1->x) < romb1->size / 2)
        {
            return romb1->data + (romb1->y + 1) * (romb1->y + 2) - 1 - (2 * romb1->y + 1 - romb1->x);
        }
        else
        {
            return romb1->data + romb1->size - 1 - (((y_max - romb1->y) + 1) * ((y_max - romb1->y) + 2) - 1 - romb1->x);
        }
    }
}

void fill_romb_x_y(romb *romb1, int arg)
{
    assert(romb1 != NULL);
    int *ptr_romb = ptr_romb_x_y(romb1);
    *ptr_romb = arg;
}

int min(int a, int b)
{
    return a < b ? a : b;
}

void print_romb_x_y(romb *romb1)
{
    int y_max = find_max_x_romb(romb1->size) - 1;
    int x = 0;
    for (int y = 0; y <= y_max; y++, printf("\n"))
    {
        x = 0;
        romb1->x = x;
        romb1->y = y;
        while ((romb1->size % 2 == 0 && romb1->x <= min(2 * romb1->y + 1, 2 * (y_max + 0.5 - romb1->y))) ||
               (romb1->size % 2 != 0 && romb1->x <= min(2 * romb1->y, 2 * (y_max - romb1->y))))
        {
            printf("[%d][%d] = %d\t", y, x, *ptr_romb_x_y(romb1));
            x++;
            romb1->x = x;
        }
    }
}

/*
int max_romb_x_y(int *data, int size)
{
    int y_max = find_max_x_romb(size) - 1;
    int x = 0;
    int y = 0;
    int max = *ptr_romb_x_y(data, x, y, size);
    for (; y <= y_max; y++)
    {
        x = 0;
        while ((size % 2 == 0 && x <= min(2 * y + 1, 2 * (y_max + 0.5 - y))) ||
               (size % 2 != 0 && x <= min(2 * y, 2 * (y_max - y))))
        {
            if (*ptr_romb_x_y(data, x, y, size) > max)
            {
                max = *ptr_romb_x_y(data, x, y, size);
            }
            x++;
        }
    }
    return max;
}
*/

// структура ромб структура треугольник как с экуатион парамс
// структура матрица и операции над ними: +, -, умножение и деление на константу и друг друга
