/*
 * strvec.c - Milestone 2: a growable array of strings.
 * Contract: include/strvec.h  (read the growth rule and the failure rules!)
 *
 * Use my_strdup from mystring.h to copy strings.
 */
#include "strvec.h"

#include <stdlib.h>

#include "mystring.h"

void strvec_init(struct strvec *v)
{
    v->items = NULL;
    v->len = 0;
    v->cap = 0;
}

int strvec_push(struct strvec *v, const char *s)
{
    char *copy;
    char **new_items;
    size_t new_cap;

    if (v == NULL || s == NULL) {
        return -1;
    }

    copy = my_strdup(s);
    if (copy == NULL) {
        return -1;
    }

    if (v->len == v->cap) {
        if (v->cap == 0) {
            new_cap = 4;
        } else {
            new_cap = v->cap * 2;
        }

        new_items = realloc(v->items, new_cap * sizeof(char *));
        if (new_items == NULL) {
            free(copy);
            return -1;
        }

        v->items = new_items;
        v->cap = new_cap;
    }

    v->items[v->len] = copy;
    v->len++;

    return 0;
}

const char *strvec_get(const struct strvec *v, size_t i)
{
    if (v == NULL || i >= v->len) {
        return NULL;
    }

    return v->items[i];
}

char *strvec_pop(struct strvec *v)
{
    if (v == NULL || v->len == 0) {
        return NULL;
    }

    v->len--;

    return v->items[v->len];
}

void strvec_clear(struct strvec *v)
{
    size_t i;

    if (v == NULL) {
        return;
    }

    for (i = 0; i < v->len; i++) {
        free(v->items[i]);
    }

    v->len = 0;
}

void strvec_free(struct strvec *v)
{
    if (v == NULL) {
        return;
    }

    strvec_clear(v);
    free(v->items);

    v->items = NULL;
    v->len = 0;
    v->cap = 0;
}
