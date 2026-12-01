/*
 * iohelp.c - Milestone 3: low-level I/O on file descriptors.
 * Contract: include/iohelp.h
 *
 * RULES (checked by "make lint"): no stdio here. Do not include <stdio.h> and
 * do not call fopen, fread, fwrite, fgets, printf, fprintf, puts, fflush, ...
 * Only the system calls read and write. Avoid writing those names followed by
 * an opening parenthesis, even in comments: the check is a plain text search.
 */
#include "iohelp.h"

#include <errno.h>
#include <unistd.h>

ssize_t write_all(int fd, const void *buf, size_t n)
{
    const char *data = buf;
    size_t total = 0;

    while (total < n) {
        ssize_t written = write(fd, data + total, n - total);

        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }

        if (written == 0) {
            errno = EIO;
            return -1;
        }

        total += (size_t)written;
    }

    return (ssize_t)total;
}

ssize_t copy_fd(int in_fd, int out_fd)
{
    char buffer[4096];
    ssize_t total = 0;

    while (1) {
        ssize_t bytes_read = read(in_fd, buffer, sizeof(buffer));

        if (bytes_read < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }

        if (bytes_read == 0) {
            return total;
        }

        if (write_all(out_fd, buffer, (size_t)bytes_read) < 0) {
            return -1;
        }

        total += bytes_read;
    }
}
