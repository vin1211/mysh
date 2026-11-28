/*
 * joblist.c - Milestone 2: a linked list of background jobs.
 * Contract: include/joblist.h
 *
 * Hint for add and remove: a "pointer to pointer" (struct job **link) that
 * points at either jl->head or some node's `next` field lets you handle the
 * first node, a middle node and the last node with the SAME code, with no
 * special case for the head.
 */
#include "joblist.h"

#include <stdio.h>
#include <stdlib.h>

#include "mystring.h"

void joblist_init(struct joblist *jl)
{
    if (jl == NULL) {
        return;
    }

    jl->head = NULL;
    jl->next_id = 1;
}

int joblist_add(struct joblist *jl, pid_t pid, const char *cmdline)
{
    struct job *new_job;
    struct job **link;

    if (jl == NULL || cmdline == NULL) {
        return -1;
    }

    new_job = malloc(sizeof(struct job));
    if (new_job == NULL) {
        return -1;
    }

    new_job->cmdline = my_strdup(cmdline);
    if (new_job->cmdline == NULL) {
        free(new_job);
        return -1;
    }

    new_job->id = jl->next_id;
    new_job->pid = pid;
    new_job->next = NULL;

    link = &jl->head;
    while (*link != NULL) {
        link = &(*link)->next;
    }

    *link = new_job;
    jl->next_id++;

    return new_job->id;
}

struct job *joblist_find_pid(const struct joblist *jl, pid_t pid)
{
    struct job *current;

    if (jl == NULL) {
        return NULL;
    }

    current = jl->head;

    while (current != NULL) {
        if (current->pid == pid) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

int joblist_remove_pid(struct joblist *jl, pid_t pid)
{
    struct job **link;
    struct job *removed;

    if (jl == NULL) {
        return -1;
    }

    link = &jl->head;

    while (*link != NULL) {
        if ((*link)->pid == pid) {
            removed = *link;
            *link = removed->next;

            free(removed->cmdline);
            free(removed);

            return 0;
        }

        link = &(*link)->next;
    }

    return -1;
}

int joblist_count(const struct joblist *jl)
{
    int count = 0;
    struct job *current;

    if (jl == NULL) {
        return 0;
    }

    current = jl->head;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    return count;
}

int joblist_format(const struct joblist *jl, char *buf, size_t size)
{
    struct job *current;
    size_t used = 0;
    int total = 0;
    int written;

    if (buf != NULL && size > 0) {
        buf[0] = '\0';
    }

    if (jl == NULL) {
        return 0;
    }

    current = jl->head;

    while (current != NULL) {
        size_t available = 0;
        char *destination = NULL;

        if (buf != NULL && used < size) {
            destination = buf + used;
            available = size - used;
        }

        written = snprintf(destination, available,
                           "[%d] %ld %s\n",
                           current->id,
                           (long)current->pid,
                           current->cmdline);

        if (written > 0) {
            total += written;
            used += (size_t)written;
        }

        current = current->next;
    }

    return total;
}

void joblist_free(struct joblist *jl)
{
    struct job *current;
    struct job *next;

    if (jl == NULL) {
        return;
    }

    current = jl->head;

    while (current != NULL) {
        next = current->next;
        free(current->cmdline);
        free(current);
        current = next;
    }

    joblist_init(jl);
}
