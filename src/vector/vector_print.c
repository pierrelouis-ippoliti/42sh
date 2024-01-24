#include "vector.h"

void vector_print(const struct vector *vector)
{
    if (!vector)
    {
        printf("\n");
        return;
    }
    if (vector->size == 0)
    {
        printf("\n");
        return;
    }
    printf("%c", vector->data[0]);
    size_t incr = 1;
    while (incr != vector->size)
    {
        printf(",%c", vector->data[incr]);
        incr++;
    }
    printf("\n");
}
