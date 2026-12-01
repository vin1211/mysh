/*
 * executor.c - Milestone 3: fork / exec / wait, redirection, pipes, signals.
 * Contract: include/executor.h  (read every paragraph: the details matter)
 *
 * RULES (checked by "make lint"): do not use the library functions that run a
 * shell command for you (the two named in executor.h). Do the fork and exec
 * yourself, and avoid writing those two names followed by an opening
 * parenthesis, even in comments: the check is a plain text search.
 *
 * Suggested structure (write these as static helpers):
 *
 *   static int  decode_status(int wstatus);   // exited -> code; signaled -> 128 + sig
 *   static int  wait_for(pid_t pid);          // waitpid, retrying on EINTR
 *   static void run_child(struct command *c); // what a child does after fork:
 *                                             //   reset signals, redirect_io, execvp,
 *                                             //   report errors, _exit; never returns
 *
 * execute_command and execute_pipe2 then become short: they fork, call
 * run_child in the child(ren), and wait in the parent.
 */
#include "executor.h"

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>


static void set_disposition(int sig, void (*handler)(int))
{
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    (void)sigaction(sig, &sa, NULL);
}

void shell_install_signal_handlers(void)
{
    set_disposition(SIGINT, SIG_IGN);
    set_disposition(SIGQUIT, SIG_IGN);
    set_disposition(SIGTSTP, SIG_IGN);
}

void shell_reset_child_signals(void)
{
    set_disposition(SIGINT, SIG_DFL);
    set_disposition(SIGQUIT, SIG_DFL);
    set_disposition(SIGTSTP, SIG_DFL);
}



int redirect_io(const struct command *cmd)
{
    int input_fd = -1;
    int output_fd = -1;

    if (cmd == NULL) {
        errno = EINVAL;
        return -1;
    }

    /* Open input first. */
    if (cmd->infile[0] != '\0') {
        input_fd = open(cmd->infile, O_RDONLY);
        if (input_fd < 0) {
            return -1;
        }
    }

    /* Open output only after input succeeds. */
    if (cmd->outfile[0] != '\0') {
        int flags = O_WRONLY | O_CREAT;

        if (cmd->append) {
            flags |= O_APPEND;
        } else {
            flags |= O_TRUNC;
        }

        output_fd = open(cmd->outfile, flags, 0644);

        if (output_fd < 0) {
            int saved_errno = errno;

            if (input_fd >= 0) {
                close(input_fd);
            }

            errno = saved_errno;
            return -1;
        }
    }

    /* Redirect stdin. */
    if (input_fd >= 0) {
        if (input_fd != STDIN_FILENO) {
            if (dup2(input_fd, STDIN_FILENO) < 0) {
                int saved_errno = errno;
                close(input_fd);
                if (output_fd >= 0) {
                    close(output_fd);
                }
                errno = saved_errno;
                return -1;
            }

            close(input_fd);
        }
    }

    /* Redirect stdout. */
    if (output_fd >= 0) {
        if (output_fd != STDOUT_FILENO) {
            if (dup2(output_fd, STDOUT_FILENO) < 0) {
                int saved_errno = errno;
                close(output_fd);
                errno = saved_errno;
                return -1;
            }

            close(output_fd);
        }
    }

    return 0;
}


static int decode_status(int wstatus)
{
    if (WIFEXITED(wstatus)) {
        return WEXITSTATUS(wstatus);
    }

    if (WIFSIGNALED(wstatus)) {
        return 128 + WTERMSIG(wstatus);
    }

    return 1;
}

static int wait_for(pid_t pid)
{
    int wstatus;
    pid_t result;

    do {
        result = waitpid(pid, &wstatus, 0);
    } while (result < 0 && errno == EINTR);

    if (result < 0) {
        return -1;
    }

    return decode_status(wstatus);
}

static void run_child(struct command *c)
{
    char *argv[MAX_ARGS + 1];
    int saved_errno;

    shell_reset_child_signals();

    if (redirect_io(c) < 0) {
        saved_errno = errno;
        dprintf(STDERR_FILENO,
                "mysh: redirection failed: %s\n",
                strerror(saved_errno));
        _exit(1);
    }

    command_argv_ptrs(c, argv);
    execvp(argv[0], argv);

    saved_errno = errno;

    dprintf(STDERR_FILENO, "mysh: %s: %s\n",
            c->argv[0], strerror(saved_errno));

    if (saved_errno == ENOENT) {
        _exit(127);
    }

    _exit(126);
}



int execute_command(struct command *cmd, struct shell_state *st)
{
    pid_t pid;
    int status;

    if (cmd == NULL || cmd->argc == 0) {
        return -1;
    }

    pid = fork();

    if (pid < 0) {
        return -1;
    }

    if (pid == 0) {
        run_child(cmd);
    }

    status = wait_for(pid);

    if (status < 0) {
        return -1;
    }

    shell_state_set_status(st, status);

    return status;
}



int execute_pipe2(struct command *left, struct command *right,
                  struct shell_state *st)
{
    int fds[2];
    pid_t left_pid;
    pid_t right_pid;
    int left_status;
    int right_status;

    if (left == NULL || right == NULL ||
        left->argc == 0 || right->argc == 0) {
        return -1;
    }

    if (pipe(fds) < 0) {
        return -1;
    }

    left_pid = fork();

    if (left_pid < 0) {
        int saved_errno = errno;
        close(fds[0]);
        close(fds[1]);
        errno = saved_errno;
        return -1;
    }

    if (left_pid == 0) {
        if (dup2(fds[1], STDOUT_FILENO) < 0) {
            _exit(1);
        }

        close(fds[0]);
        close(fds[1]);

        run_child(left);
    }

    right_pid = fork();

    if (right_pid < 0) {
        int saved_errno = errno;

        close(fds[0]);
        close(fds[1]);

        (void)wait_for(left_pid);

        errno = saved_errno;
        return -1;
    }

    if (right_pid == 0) {
        if (dup2(fds[0], STDIN_FILENO) < 0) {
            _exit(1);
        }

        close(fds[0]);
        close(fds[1]);

        run_child(right);
    }

    close(fds[0]);
    close(fds[1]);

    left_status = wait_for(left_pid);
    right_status = wait_for(right_pid);

    if (left_status < 0 || right_status < 0) {
        return -1;
    }

    shell_state_set_status(st, right_status);

    return right_status;
}
