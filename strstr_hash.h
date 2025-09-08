#ifndef HASH_H
#define HASH_H

const char *my_strstr_hash(const char *str1, const char *str2);

const char *compare_by_symbols(const char *str1, const char *str2, int count);

unsigned long int create_hash(const char *str, int k, long int p, int count);

unsigned long int update_hash(long int last, char leaving, char entering, int p, int k, int count);

#endif // HASH_H