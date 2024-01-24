#include "vector.h"

struct vector *vector_append(struct vector *vector, int character)
{
    if (!vector)
        return NULL;
    int index = vector->size;
    if (vector->size >= vector->capacity)
    {
        vector = vector_resize(vector, vector->size + 1);
        vector->capacity = vector->size * 2;
    }
    vector->data[index] = character;
    vector->size += 1;
    return vector;
}
