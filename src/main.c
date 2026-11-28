
/*
 * main.c - the shell's main loop (Milestone 1).
 */
#include <stdio.h>
#include <string.h>

#include "builtin.h"
#include "input.h"
#include "shell_state.h"

int main(void)
{
    struct shell_state st;
    char line[1024];
    char prompt[64];
    char *trimmed;
    int result;

    shell_state_init(&st);

    while (st.running) {

        /* 1. Display the prompt. */
        shell_state_format_prompt(&st, prompt, sizeof(prompt));
        printf("%s", prompt);
        fflush(stdout);

        /* 2. Read one line of input. */
        result = read_line(stdin, line, sizeof(line));

        if (result == READ_EOF) {
            printf("\n");
            break;
        }

        if (result == READ_TOO_LONG) {
            fprintf(stderr, "mysh: line too long\n");
            shell_state_set_status(&st, 1);
            continue;
        }

        /* 3. Remove leading and trailing whitespace. */
        trimmed = str_trim(line);

        if (trimmed == NULL || *trimmed == '\0') {
            continue;
        }

        /* 4. Handle the exit built-in. */
        if (builtin_lookup(trimmed) == BUILTIN_EXIT) {
            st.running = 0;
            break;
        }

        /* 5. Echo ordinary input for Milestone 1. */
        printf("You said: %s\n", trimmed);
        shell_state_set_status(&st, 0);
    }

    return 0;
}
