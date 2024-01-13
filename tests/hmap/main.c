#include "../../src/hmap/hmap.h"

struct shell *g_42sh = NULL;

int main(void)
{
    g_42sh = malloc(sizeof(struct shell));
    struct hmap *hmap = hmap_init();
    g_42sh->hmap = hmap;
    int *data = hmalloc(sizeof(int));
    *data = 125437;
    int *c = hmalloc(sizeof(int));
    *c = 65465477;
    int *d = hmalloc(sizeof(int));
    *d = 14;
    printf("before: %d\n", (*data) + (*c) + (*d));
    hfree(c);
    hfree(data);
    hfree(d);
    hmap_destroy();
    free(g_42sh);
    return 0;
}
