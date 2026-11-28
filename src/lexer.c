/*
 * lexer.c - Milestone 2: splitting a line into tokens.
 * Contract: include/lexer.h  (all the rules and examples are there)
 *
 * RULES (checked by "make lint"): no strtok, strsep or sscanf. Do the
 * splitting yourself, one character at a time.
 *
 * Suggested design: walk the line with an index i. Keep ONE scratch buffer
 * (malloc'ed once, as long as the whole line + 1: no token can be longer) and
 * build the current token in it, then strvec_push the finished token. Three
 * cases at each step:
 *     whitespace        -> skip it
 *     operator char     -> the token is that operator (or ">>")
 *     anything else     -> a word: keep reading until unquoted whitespace or an
 *                          operator; when you see a quote, copy everything up
 *                          to the matching quote (without the quote characters)
 * Whatever goes wrong, free the scratch buffer, empty `out`, and return the
 * right error code.
 */
#include "lexer.h"

#include <stdlib.h>

#include "mystring.h"

int tokenize(const char *line, struct strvec *out)
{
    char *buffer;
    size_t i = 0;
    size_t j;
    size_t len;
    int count = 0;
    char quote;

    if (line == NULL || out == NULL) {
        return LEX_ERR_NOMEM;
    }

    strvec_clear(out);

    len = my_strlen(line);
    buffer = malloc(len + 1);

    if (buffer == NULL) {
        return LEX_ERR_NOMEM;
    }

    while (line[i] != '\0') {
        /* Skip whitespace */
        if (line[i] == ' ' || line[i] == '\t' ||
            line[i] == '\n' || line[i] == '\r' ||
            line[i] == '\v' || line[i] == '\f') {
            i++;
            continue;
        }

        /* Handle operators */
        if (line[i] == '|' || line[i] == '<' ||
            line[i] == '>' || line[i] == '&') {

            buffer[0] = line[i];
            buffer[1] = '\0';
            i++;

            if (buffer[0] == '>' && line[i] == '>') {
                buffer[1] = '>';
                buffer[2] = '\0';
                i++;
            }

            if (strvec_push(out, buffer) != 0) {
                free(buffer);
                strvec_clear(out);
                return LEX_ERR_NOMEM;
            }

            count++;
            continue;
        }

        /* Build a word */
        j = 0;

        while (line[i] != '\0') {
            if (line[i] == ' ' || line[i] == '\t' ||
                line[i] == '\n' || line[i] == '\r' ||
                line[i] == '\v' || line[i] == '\f') {
                break;
            }

            if (line[i] == '|' || line[i] == '<' ||
                line[i] == '>' || line[i] == '&') {
                break;
            }

            /* Handle quoted text */
            if (line[i] == '\'' || line[i] == '"') {
                quote = line[i];
                i++;

                while (line[i] != '\0' && line[i] != quote) {
                    buffer[j++] = line[i++];
                }

                if (line[i] == '\0') {
                    free(buffer);
                    strvec_clear(out);
                    return LEX_ERR_QUOTE;
                }

                i++;
                continue;
            }

            buffer[j++] = line[i++];
        }

        buffer[j] = '\0';

        if (strvec_push(out, buffer) != 0) {
            free(buffer);
            strvec_clear(out);
            return LEX_ERR_NOMEM;
        }

        count++;
    }

    free(buffer);
    return count;
}
