#include <string.h>

#ifndef STRUCT
#define STRUCT
struct triangle
{
    int *data;
    int x;
    int y;
};

struct romb
{
    int *data;
    int x;
    int y;
    size_t size;
};
#endif // STRUCT