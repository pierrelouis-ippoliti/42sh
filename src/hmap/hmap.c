#include "hmap.h"

struct hmap *hmap_init(void)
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
    while (bef->right)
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
        if (bef->left)
        {
            bef->left->right = bef->right;
        }
        else
        {
            g_42sh->hmap->root = bef->right;
        }
        if (bef->right)
        {
            bef->right->left = bef->left;
        }
        free(bef);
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

void *hcalloc(size_t nmemb, size_t size)
{
    void *adr = calloc(nmemb, size);
    if (!adr)
        return NULL;
    push_hmap(adr);
    return adr;
}

void *hrealloc(void *ptr, size_t size)
{
    remove_hmap(ptr);
    void *adr = realloc(ptr, size);
    if (!adr)
        return NULL;
    push_hmap(adr);
    return adr;
}

void hfree(void *ptr)
{
    if (ptr)
    {
        remove_hmap(ptr);
        free(ptr);
    }
}

void free_hmap(void)
{
    struct hmap_link *node = g_42sh->hmap->root;
    if (!node)
        return;
    while (node)
    {
        if (node->ptr)
            free(node->ptr);
        struct hmap_link *del = node;
        node = node->right;
        g_42sh->hmap->root = node;
        free(del);
    }
    return;
}

void hmap_destroy(void)
{
    free_hmap();
    free(g_42sh->hmap);
}

char *hstrdup(const char *str)
{
    char *res = hmalloc(sizeof(char) * (strlen(str) + 1));
    if (!res)
        return (NULL);
    strcpy(res, str);
    return (res);
}
