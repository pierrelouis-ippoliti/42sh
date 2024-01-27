#ifndef HMAP_H
#define HMAP_H

#include <stdlib.h>

struct hmap_link
{
    void *ptr;
    struct hmap_link *left;
    struct hmap_link *right;
};

struct hmap
{
    struct hmap_link *root;
};

/**
** \brief Initiliaze the hmap struct
** \return a pointer to the hmap struct
*/
struct hmap *hmap_init(void);

/**
** \brief POSIX malloc but also adds to linked-list
** \param size allocates size bytes
** \return a pointer to the allocated memory
*/
void *hmalloc(size_t size);

/**
** \brief POSIX calloc but also adds to linked-list
** \param nmemb size of each member
** \param size allocates size nmemb
** \return a pointer to the allocated memory
*/
void *hcalloc(size_t nmemb, size_t size);
/**
** \brief POSIX free but also removes from linked-list
** \param adr address of the pointer to free
*/
void hfree(void *adr);

/**
** \brief Free everything allocated by hmalloc() thanks to the linked-list
*/
void free_hmap(void);

/**
** \brief POSIX realloc but also adds to linked-list
** \param ptr ddress of the pointer to realloc
** \param size allocates size bytes
** \return a pointer to the reallocated memory
*/
void *hrealloc(void *ptr, size_t size);

/**
** \brief Free everything allocated by hmap (even struct)
*/
void hmap_destroy(void);

/**
 ** \brief POSIX strdup but also adds to linked-list
 ** \param ptr ddress of the pointer to realloc
 ** \return a pointer to the duplicated string
 */
char *hstrdup(const char *str);

#include "../main/shell.h"

#endif /* HMAP_H */
