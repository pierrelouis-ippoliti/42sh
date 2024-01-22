#include "vector.h"

struct vector *vector_reset(struct vector *vector, size_t n)
{
    if (vector != NULL)
    {
        hfree(vector->data);
        vector->data = hcalloc(n, sizeof(char));
        if (vector->data == NULL)
        {
            return NULL;
        }
        vector->capacity = n;
        vector->size = 0;
        return vector;
    }
    return NULL;
}
