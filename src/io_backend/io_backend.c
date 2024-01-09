#include "io_backend.h"

#include <stdio.h>

struct io_backend *io_create(void)
{
}

void io_free(struct io_backend *io)
{
    fclose(io)
}

int test(void)
{
	return (1);
}
