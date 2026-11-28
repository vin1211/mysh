
/*
 * input.c - Milestone 1: reading one line of input, and trimming it.
 * Contract: include/input.h
 */
#include "input.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int read_line(FILE *in, char *buf, size_t size)
{
    size_t len;
    int ch;

    if (fgets(buf, (int)size, in) == NULL) {
        return READ_EOF;
    }

    len = strlen(buf);

    /* If fgets read a newline, remove it and return the line length. */
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        return (int)(len - 1);
    }

    /*
     * No newline was read. Check the next character to determine
     * whether the line fits, ends at EOF, or is too long.
     */
    ch = fgetc(in);

    if (ch == EOF) {
        return (int)len;
    }

    if (ch == '\n') {
        return (int)len;
    }

    /* The line is too long. Discard the rest of this line. */
    while (ch != '\n' && ch != EOF) {
        ch = fgetc(in);
    }

    return READ_TOO_LONG;
}

char *str_trim(char *s)
{
    char *start;
    char *end;

    if (s == NULL) {
        return NULL;
    }

    /* Skip whitespace at the beginning. */
    start = s;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }

    /* Find the end of the remaining string. */
    end = start + strlen(start);

    /* Remove whitespace at the end. */
    while (end > start && isspace((unsigned char)*(end - 1))) {
        end--;
    }

    *end = '\0';

    return start;
}
