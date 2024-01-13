#include "hmap.h"

struct hmap *hmap_init()
{
    struct hmap *h = malloc(sizeof(struct hmap));
    h->root = NULL;
    return h;
}

void push_hmap(void *ptr)
{
    if (!g_42sh->hmap)
        return;
    struct hmap_link *l = malloc(sizeof(struct hmap_link));
    l->right = NULL;
    l->ptr = ptr;
    if (!g_42sh->hmap->root)
    {
        l->left = NULL;
        g_42sh->hmap->root = l;
        return;
    }
    struct hmap_link *bef = g_42sh->hmap->root;
    while (bef->right != NULL)
    {
        bef = bef->right;
    }
    bef->right = l;
    l->left = bef;
    return;
}

void remove_hmap(void *ptr)
{
    if (!g_42sh->hmap)
        return;
    if (!g_42sh->hmap->root)
        return;
    struct hmap_link *bef = g_42sh->hmap->root;
    while (bef && bef->ptr != ptr)
    {
        bef = bef->right;
    }
    if (bef)
    {
    }
}

void *hmalloc(size_t size)
{
    void *adr = malloc(size);
    if (!adr)
        return NULL;
    push_hmap(adr);
    return adr;
}

void free_hmap()
{
    return;
}
