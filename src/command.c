/*
 * command.c - Milestone 1: the shell's data model.
 *
 * The contract for every function is in include/command.h. Read it first.
 * You may use <string.h> and <stdio.h> in this file.
 *
 * Delete each "(void)x;" line as you start using that parameter; those lines
 * only exist so the empty starter code compiles without warnings.
 */
#include "command.h"

#include <stdio.h>
#include <string.h>

static size_t append_text(char *buf, size_t size, size_t offset,
                          const char *text)
{
    size_t i;
    size_t len = strlen(text);

    for (i = 0; i < len; i++) {
        if (size > 0 && offset + i < size - 1) {
            buf[offset + i] = text[i];
        }
    }

    return offset + len;
}

void command_init(struct command *cmd)
{
    int i;

    if (cmd == NULL) {
        return;
    }

    cmd->argc = 0;

    for (i = 0; i < MAX_ARGS; i++) {
        cmd->argv[i][0] = '\0';
    }

    cmd->infile[0] = '\0';
    cmd->outfile[0] = '\0';
    cmd->append = 0;
}

int command_add_arg(struct command *cmd, const char *arg)
{
    size_t len;

    if (cmd == NULL || arg == NULL) {
        return -1;
    }

    if (cmd->argc >= MAX_ARGS) {
        return -1;
    }

    len = strlen(arg);

    if (len > MAX_ARG_LEN) {
        return -1;
    }

    strcpy(cmd->argv[cmd->argc], arg);
    cmd->argc++;

    return 0;
}

int command_set_infile(struct command *cmd, const char *path)
{
    size_t len;

    if (cmd == NULL || path == NULL) {
        return -1;
    }

    if (path[0] == '\0') {
        return -1;
    }

    len = strlen(path);

    if (len > MAX_PATH_LEN) {
        return -1;
    }

    strcpy(cmd->infile, path);

    return 0;
}

int command_set_outfile(struct command *cmd, const char *path, int append)
{
    size_t len;

    if (cmd == NULL || path == NULL) {
        return -1;
    }

    if (path[0] == '\0') {
        return -1;
    }

    len = strlen(path);

    if (len > MAX_PATH_LEN) {
        return -1;
    }

    strcpy(cmd->outfile, path);

    if (append != 0) {
        cmd->append = 1;
    } else {
        cmd->append = 0;
    }

    return 0;
}

void command_argv_ptrs(struct command *cmd, char *out[MAX_ARGS + 1])
{
    int i;

    for (i = 0; i < cmd->argc; i++) {
        out[i] = cmd->argv[i];
    }

    out[cmd->argc] = NULL;
}

int command_format(const struct command *cmd, char *buf, size_t size)
{
    size_t offset = 0;
    int i;
    int first = 1;

    if (size > 0) {
        buf[0] = '\0';
    }

    if (cmd == NULL) {
        return 0;
    }

    for (i = 0; i < cmd->argc; i++) {
        if (!first) {
            offset = append_text(buf, size, offset, " ");
        }

        offset = append_text(buf, size, offset, cmd->argv[i]);
        first = 0;
    }

    if (cmd->infile[0] != '\0') {
        if (!first) {
            offset = append_text(buf, size, offset, " ");
        }

        offset = append_text(buf, size, offset, "<");
        offset = append_text(buf, size, offset, " ");
        offset = append_text(buf, size, offset, cmd->infile);
        first = 0;
    }

    if (cmd->outfile[0] != '\0') {
        if (!first) {
            offset = append_text(buf, size, offset, " ");
        }

        if (cmd->append) {
            offset = append_text(buf, size, offset, ">>");
        } else {
            offset = append_text(buf, size, offset, ">");
        }

        offset = append_text(buf, size, offset, " ");
        offset = append_text(buf, size, offset, cmd->outfile);
    }

    if (size > 0) {
        if (offset < size) {
            buf[offset] = '\0';
        } else {
            buf[size - 1] = '\0';
        }
    }

    return (int)offset;
}

void pipeline_init(struct pipeline *pl)
{
    int i;

    if (pl == NULL) {
        return;
    }

    pl->ncmds = 0;
    pl->background = 0;

    for (i = 0; i < MAX_CMDS; i++) {
        command_init(&pl->cmds[i]);
    }
}
