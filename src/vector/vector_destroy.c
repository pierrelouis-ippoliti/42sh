#include "vector.h"

void vector_destroy(struct vector *vector)
{
    if (vector != NULL)
    {
        hfree(vector->data);
        hfree(vector);
    }
}
