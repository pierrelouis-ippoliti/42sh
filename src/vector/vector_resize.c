#include "vector.h"

struct vector *vector_resize(struct vector *vector, size_t n)
{
    if (!vector)
        return NULL;
    if (vector->capacity > n)
    {
        vector->data = hrealloc(vector->data, sizeof(char) * n);
        vector->capacity = n;
        vector->size = n;
    }
    else if (vector->capacity < n)
    {
        vector->data = hrealloc(vector->data, sizeof(char) * n);
        vector->capacity = n;
    }
    return vector;
}
