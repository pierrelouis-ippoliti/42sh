#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

#include "../hmap/hmap.h"

#define VECTOR_DEFAULT_SIZE 128
struct vector
{
    size_t size;
    size_t capacity;
    char *data;
};

struct vector *vector_init(size_t n);
void vector_destroy(struct vector *vector);
struct vector *vector_resize(struct vector *vector, size_t n);
struct vector *vector_append(struct vector *vector, int character);
void vector_print(const struct vector *vector);
struct vector *vector_reset(struct vector *vector, size_t n);
struct vector *vector_insert(struct vector *vector, size_t i, int character);
struct vector *vector_remove(struct vector *vector, size_t i);

#endif /* ! VECTOR_H */
