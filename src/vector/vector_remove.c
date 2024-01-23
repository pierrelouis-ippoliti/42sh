#include "vector.h"

struct vector *vector_remove(struct vector *vector, size_t i)
{
    if (vector != NULL)
    {
        if (i >= vector->size || i >= vector->capacity)
        {
            return NULL;
        }
        size_t incr = i;
        while ((incr < (vector->size - 1)) || (incr < (vector->capacity - 1)))
        {
            vector->data[incr] = vector->data[incr + 1];
            incr++;
        }
        vector->size -= 1;
        if (vector->size < (vector->capacity / 2))
        {
            vector->capacity /= 2;
        }
        return vector;
    }
    return NULL;
}
