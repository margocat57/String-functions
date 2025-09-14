#ifndef STRING_FUNC_H
#define STRING_FUNC_H

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <limits.h>

#include "structures_consts.h"

int my_puts(const char *str);

char *my_strchr(const char *str, int ch);

size_t my_strlen(const char *str);

char *my_strcpy(char *dst, const char *src);

char *my_strncpy(char *dest, const char *src, size_t count);

char *strCAT(char *dest, const char *src);

char *strnCAT(char *dest, const char *src, size_t count);

char *my_strdup(const char *str);

char *my_fgets(char *str, int num, FILE *stream);

ssize_t my_getline(char **line_ptr, size_t *n, FILE *stream);

const char *my_strstr(const char *str1, const char *str2);

const char *my_strstr_hash(const char *str1, const char *str2);

const char *compare_by_symbols(const char *str1, const char *str2, int count);

unsigned long int create_hash(const char *str, int k, long int p, int count);

unsigned long int update_hash(long int last, char leaving, char entering, int p, int k, int count);

char *my_strtok(char *str, const char *delim);

size_t my_strspn(const char *str, const char *delim);

size_t my_strcspn(const char *string1, const char *string2);

int my_atoi(const char *str);

const unsigned char *strstr_MUR_symb(const unsigned char *string, const unsigned char *substring);

int triangle_x_y(triangle *tr);

void fill_triangle_x_y(triangle *tr, int arg);

void print_triangle(triangle *tr, int size);

int find_max_x_romb(int num_of_elem);

int *ptr_romb_x_y(romb *romb1);

void fill_romb_x_y(romb *romb1, int arg);

int min(int a, int b);

void print_romb_x_y(romb *romb1);

// int max_romb_x_y(int *data, int size);

#endif // STRING_FUNC_H