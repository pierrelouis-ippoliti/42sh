#include "../../src/hmap/hmap.h"

hshell *g_42sh = NULL;

int main(void)
{
    g_42sh = malloc(sizeof(hshell));
    // struct hmap *hmap = hmap_init();
    // g_42sh->hmap = hmap;
    // char *str = hmalloc(sizeof(char) * 12);
    // hfree(str);
    // hmap_destroy();
    free(g_42sh);
    return 0;
}
