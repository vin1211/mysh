/*
 * mystring.c - Milestone 2: your own <string.h> functions.
 * Contract: include/mystring.h  (behave EXACTLY like the libc versions)
 *
 * RULES (checked by "make lint"):
 *   - do not include <string.h>
 *   - do not call any libc string or memory function from this file
 *   - <stdlib.h> is fine, for malloc
 * Also avoid writing the libc function names followed by an opening
 * parenthesis, even inside comments: the lint check is a plain text search.
 *
 * Hint: work with pointers, not indexes, in at least a couple of these. Try
 * writing my_strlen with a pointer that walks to the terminating '\0'.
 */
#include "mystring.h"

#include <stdlib.h>

size_t my_strlen(const char *s)
{
    const char *start = s;

    while (*s != '\0') {
        s++;
    }

    return (size_t)(s - start);
}

int my_strcmp(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {
        a++;
        b++;
    }

    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

int my_strncmp(const char *a, const char *b, size_t n)
{
    while (n > 0 && *a == *b && *a != '\0') {
        a++;
        b++;
        n--;
    }

    if (n == 0) {
        return 0;
    }

    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

char *my_strcpy(char *dst, const char *src)
{
    char *original_dst = dst;

    while (*src != '\0') {
        *dst = *src;
        dst++;
        src++;
    }

    *dst = '\0';

    return original_dst;
}

char *my_strncpy(char *dst, const char *src, size_t n)
{
    char *original_dst = dst;
    size_t i = 0;

    while (i < n && src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }

    while (i < n) {
        dst[i] = '\0';
        i++;
    }

    return original_dst;
}

char *my_strchr(const char *s, int c)
{
    char target = (char)c;

    while (*s != target) {
        if (*s == '\0') {
            return NULL;
        }
        s++;
    }

    return (char *)s;
}

char *my_strdup(const char *s)
{
    char *copy;
    size_t len;

    if (s == NULL) {
        return NULL;
    }

    len = my_strlen(s);
    copy = malloc(len + 1);

    if (copy == NULL) {
        return NULL;
    }

    my_strcpy(copy, s);

    return copy;
}
