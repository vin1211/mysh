/*
 * parser.c - Milestone 2: tokens -> struct pipeline.
 * Contract: include/parser.h  (the grammar and every rule are there)
 *
 * Suggested design: call pipeline_init(out); keep a pointer `cur` to the
 * command being filled in (starting with out->cmds[0], out->ncmds = 1); then
 * loop over the tokens and decide for each one:
 *     "|"            -> validate the command you just finished, move `cur` on
 *     "<", ">", ">>" -> the NEXT token is the file name: validate, store, skip it
 *     "&"            -> must be the last token
 *     anything else  -> a word: command_add_arg
 * After the loop, check that the last command has at least one word.
 *
 * Write small helpers such as  is_operator(const char *)  to keep the main
 * function readable, and use my_strcmp (not ==) to compare strings.
 */
#include "parser.h"

#include "mystring.h"

static int is_operator(const char *token)
{
    return my_strcmp(token, "|") == 0 ||
           my_strcmp(token, "<") == 0 ||
           my_strcmp(token, ">") == 0 ||
           my_strcmp(token, ">>") == 0 ||
           my_strcmp(token, "&") == 0;
}

int parse_pipeline(const struct strvec *tokens, struct pipeline *out)
{
    int i;
    int word_count = 0;
    struct command *cur;
    const char *token;
    const char *filename;

    if (tokens == NULL || out == NULL) {
        return PARSE_ERR_SYNTAX;
    }

    pipeline_init(out);

    if (tokens->len == 0) {
        return PARSE_EMPTY;
    }

    out->ncmds = 1;
    cur = &out->cmds[0];

    for (i = 0; i < (int)tokens->len; i++) {
        token = strvec_get(tokens, (size_t)i);

        if (my_strcmp(token, "|") == 0) {
            if (cur->argc == 0) {
                return PARSE_ERR_SYNTAX;
            }

            if (out->ncmds >= MAX_CMDS) {
                return PARSE_ERR_TOO_MANY_CMDS;
            }

            out->ncmds++;
            cur = &out->cmds[out->ncmds - 1];
            word_count = 0;
            continue;
        }

        if (my_strcmp(token, "&") == 0) {
            if (i != (int)tokens->len - 1 || cur->argc == 0) {
                return PARSE_ERR_SYNTAX;
            }

            out->background = 1;
            continue;
        }

        if (my_strcmp(token, "<") == 0 ||
            my_strcmp(token, ">") == 0 ||
            my_strcmp(token, ">>") == 0) {

            if (i + 1 >= (int)tokens->len) {
                return PARSE_ERR_SYNTAX;
            }

            filename = strvec_get(tokens, (size_t)(i + 1));

            if (is_operator(filename) || my_strlen(filename) == 0) {
                return PARSE_ERR_SYNTAX;
            }

            if (my_strcmp(token, "<") == 0) {
                if (out->ncmds != 1 || cur->infile[0] != '\0') {
                    return PARSE_ERR_SYNTAX;
                }

                if (command_set_infile(cur, filename) != 0) {
                    return my_strlen(filename) > MAX_PATH_LEN
                               ? PARSE_ERR_TOO_LONG
                               : PARSE_ERR_SYNTAX;
                }
            } else {
                if (out->ncmds != 0 &&
                    out->ncmds != MAX_CMDS &&
                    i < (int)tokens->len - 1) {
                    /* Output redirection must be in the last command.
                       Checked again after the full pipeline below. */
                }

                if (cur->outfile[0] != '\0') {
                    return PARSE_ERR_SYNTAX;
                }

                if (command_set_outfile(
                        cur, filename, my_strcmp(token, ">>") == 0) != 0) {
                    return my_strlen(filename) > MAX_PATH_LEN
                               ? PARSE_ERR_TOO_LONG
                               : PARSE_ERR_SYNTAX;
                }
            }

            i++;
            continue;
        }

        if (my_strlen(token) > MAX_ARG_LEN) {
            return PARSE_ERR_TOO_LONG;
        }

        if (word_count >= MAX_ARGS) {
            return PARSE_ERR_TOO_MANY_ARGS;
        }

        if (command_add_arg(cur, token) != 0) {
            return PARSE_ERR_TOO_MANY_ARGS;
        }

        word_count++;
    }

    if (cur->argc == 0) {
        return PARSE_ERR_SYNTAX;
    }

    /* Validate redirection placement across the pipeline. */
    for (i = 0; i < out->ncmds; i++) {
        if (i != 0 && out->cmds[i].infile[0] != '\0') {
            return PARSE_ERR_SYNTAX;
        }

        if (i != out->ncmds - 1 &&
            out->cmds[i].outfile[0] != '\0') {
            return PARSE_ERR_SYNTAX;
        }
    }

    return PARSE_OK;
}
