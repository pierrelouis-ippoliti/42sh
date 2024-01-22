#include "vector.h"

struct vector *vector_init(size_t n)
{
    struct vector *new_vector = hmalloc(sizeof(struct vector));
    if (new_vector != NULL)
    {
        new_vector->capacity = n;
        new_vector->size = 0;
        new_vector->data = hmalloc(sizeof(char) * n);
        return new_vector;
    }
    return NULL;
}
