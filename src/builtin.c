/*
 * builtin.c - Milestone 1: recognising the built-in command names.
 * Contract: include/builtin.h
 */
#include "builtin.h"

#include <stddef.h>
#include <string.h>

struct builtin_entry {
    const char *name;
    enum builtin_id id;
};

static const struct builtin_entry builtins[] = {
    {"exit", BUILTIN_EXIT},
    {"cd", BUILTIN_CD},
    {"pwd", BUILTIN_PWD},
    {"help", BUILTIN_HELP},
    {"jobs", BUILTIN_JOBS},
    {"history", BUILTIN_HISTORY}
};

enum builtin_id builtin_lookup(const char *name)
{
    size_t i;

    if (name == NULL) {
        return BUILTIN_NONE;
    }

    for (i = 0; i < sizeof(builtins) / sizeof(builtins[0]); i++) {
        if (strcmp(name, builtins[i].name) == 0) {
            return builtins[i].id;
        }
    }

    return BUILTIN_NONE;
}

const char *builtin_name(enum builtin_id id)
{
    size_t i;

    for (i = 0; i < sizeof(builtins) / sizeof(builtins[0]); i++) {
        if (builtins[i].id == id) {
            return builtins[i].name;
        }
    }

    return NULL;
}
