#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

int hash(char *name, int mod) {
    int h = 0;
    int i = 0;
    unsigned char c = 0;
    while ((c = name[i]) != 0) {
        h = (h * 31 + c) % mod;
        i++;
    }
    return h;
}

// Finds a city, returns NULL if it does not exist.
city *find_city(map *m, char *name) {
    for (city *cur = m->table[hash(name, MOD)]; cur != NULL; cur = cur->next)
        if (strcmp(cur->name, name) == 0)
            return cur;
    return NULL;
}

// Finds a city, or creates it (with the next free id) if it does not exist.
city *lookup(map *m, char *name) {
    int index = hash(name, MOD);
    city *cur = m->table[index];
    while (cur != NULL) {
        if (strcmp(cur->name, name) == 0)
            return cur;
        cur = cur->next;
    }
    city *c = malloc(sizeof(city));
    c->name = strdup(name);
    c->first = NULL;
    c->id = m->n;
    c->next = m->table[index];
    m->table[index] = c;

    if (m->n == m->capacity) {            // grow the id array
        m->capacity *= 2;
        m->by_id = realloc(m->by_id, m->capacity * sizeof(city *));
    }
    m->by_id[m->n] = c;
    m->n++;
    return c;
}

// Adds a connection in both directions (the tracks go both ways).
void connect(city *src, city *dst, int time) {
    connection *ab = malloc(sizeof(connection));
    ab->destination_city = dst;
    ab->time = time;
    ab->next = src->first;
    src->first = ab;

    connection *ba = malloc(sizeof(connection));
    ba->destination_city = src;
    ba->time = time;
    ba->next = dst->first;
    dst->first = ba;
}

map *graph(char *file) {
    FILE *fptr = fopen(file, "r");
    if (fptr == NULL) {
        perror("Error opening file");
        return NULL;
    }
    map *m = malloc(sizeof(map));
    m->table = calloc(MOD, sizeof(city *));
    m->n = 0;
    m->capacity = 64;
    m->by_id = malloc(m->capacity * sizeof(city *));

    char *lineptr = malloc(BUFFER);
    size_t n = BUFFER;
    while (getline(&lineptr, &n, fptr) > 0) {
        char *src_name = strtok(lineptr, ",");
        char *dst_name = strtok(NULL, ",");
        char *dist_str = strtok(NULL, ",");   // also works for the line with a trailing comma
        if (src_name && dst_name && dist_str) {
            city *src = lookup(m, src_name);
            city *dst = lookup(m, dst_name);
            connect(src, dst, atoi(dist_str));
        }
    }
    fclose(fptr);
    free(lineptr);
    return m;
}
