#include "vectorector.h"

struct vector *vector_insert(struct vector *vector, size_t i, int character)
{
    if (!vector)
        return NULL;
    if (i > vector->size)
        return NULL;
    else if (i == vector->size)
        return vector_append(vector, character);
    else if (i < vector->size)
    {
        size_t incr = vector->size;
        while (incr != i)
        {
            vector->data[incr] = vector->data[incr - 1];
            incr--;
        }
        vector->data[i] = character;
        vector->size += 1;
        if (vector->capacity == vector->size)
            vector = vector_resize(vector, vector->capacity * 2);
    }
    return vector;
}
