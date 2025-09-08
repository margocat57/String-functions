#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <limits.h>
#include <math.h>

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
    // красивая особенность size_t - она не хранит отрицательных значений, а нам это и не надо
    // потому что вхождения символов не могут быть отрицательными
    // но хранит -1 как максимальное значение size_t
    assert(string != NULL);
    assert(substring != NULL);
    size_t len_str = strlen((const char *)string);
    size_t len_sub_str = strlen((const char *)substring);

    // создаем массив для хранения посоледних вхождений символов
    size_t *last_occ_symb = (size_t *)calloc(UCHAR_MAX + 1, sizeof(size_t));
    assert(last_occ_symb != NULL);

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
                free(last_occ_symb);
                return string + idx;
            }
        }
        // иначе увеличиваем индекс элемента, которым закончится проверка в след итерации цикла
        idx += idx_from_end - last_occ_symb[string[idx + idx_from_end]];
    }
    free(last_occ_symb);
    return NULL;
}