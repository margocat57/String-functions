#include <assert.h>
#include <math.h>
#include "string.h"

unsigned long int create_hash(const char *str, int k, long int p, int count)
{
    assert(str != NULL);

    unsigned long int hash_str = 0;
    const char *start = str;
    for (int i = 0; i < count; i++)
    {
        hash_str += (int)(*start * (int)pow(k, i));
        start++;
    }
    hash_str = hash_str % p;
    return hash_str;
}

unsigned long int update_hash(long int last, char leaving, char entering, int p, int k, int count)
{
    last = ((last - leaving) / k) % p;
    last = last + (entering * (int)pow(k, count - 1));
    return last;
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
    for (int i = 0; i < count; i++)
    {
        res *= ((*ptr1) == str2[count]);
        ptr1++;
    }
    if (res == 1)
    {
        return str1;
    }
    return NULL;
}

const char *my_strstr_hash(const char *str1, const char *str2)
{
    assert(str1 != NULL);
    assert(str2 != NULL);

    int k = 53;
    unsigned long int p = 1e9 + 9;
    // unsigned long int x = 188679247;
    // (k * x) % p == 1

    int count2 = strlen(str2);
    unsigned long int hash_str2 = create_hash(str2, k, p, count2);
    unsigned long int hash_str1 = create_hash(str1, k, p, count2);

    while (*(str1 + count2 - 1) != '\0')
    {
        if (hash_str1 == hash_str2)
        {
            const char *is_equal = compare_by_symbols(str1, str2, count2);
            if (is_equal != NULL)
            {
                return is_equal;
            }
        }
        hash_str1 = update_hash(hash_str1, *str1, *(str1 + count2), p, k, count2);
        str1++;
    }
    return NULL;
}