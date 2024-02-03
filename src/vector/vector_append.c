#include "vector.h"

struct vector *vector_append(struct vector *vector, int character)
{
    if (!vector)
        return NULL;
    int index = vector->size;
    if (vector->size >= vector->capacity)
    {
        vector = vector_resize(vector, vector->size * 2);
        //        vector->capacity = vector->size * 2;
    }
    //    printf("index: %d\n", index);
    //    printf("size: %ld\n", vector->size);
    //    printf("capacity: %ld\n", vector->capacity);
    vector->data[index] = character;
    vector->size += 1;
    return vector;
}
