/*
 * shell_state.c - Milestone 1: the shell's state and its prompt.
 * Contract: include/shell_state.h
 */
#include "shell_state.h"

#include <stdio.h>

void shell_state_init(struct shell_state *st)
{
    if (st == NULL) {
        return;
    }

    st->last_status = 0;
    st->running = 1;
}

void shell_state_set_status(struct shell_state *st, int status)
{
    if (st == NULL) {
        return;
    }

    st->last_status = (unsigned int)status & 0xFFu;
}

int shell_state_format_prompt(const struct shell_state *st,
                              char *buf, size_t size)
{
    if (st->last_status == 0) {
        return snprintf(buf, size, "mysh> ");
    }

    return snprintf(buf, size, "[%d] mysh> ", st->last_status);
}
