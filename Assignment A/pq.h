#ifndef PQ_H
#define PQ_H
#include <stdbool.h>
#include "graph.h"

typedef struct path {
    city *city;    // the city we reach
    city *prev;    // the city we came from (NULL for the start)
    int dist;      // total minutes from the origin
} path;

typedef struct pq {
    path *array;
    int size;
    int capacity;
} pq;

pq *pq_new(int capacity);
void pq_add(pq *q, path p);
path pq_remove(pq *q);     // removes and returns the path with the smallest dist
bool pq_empty(pq *q);
void pq_free(pq *q);

#endif
