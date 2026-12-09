#ifndef DIJKSTRA_H
#define DIJKSTRA_H
#include "graph.h"
#include "pq.h"

// A path is a city we reach, the city we came from and the total distance from the origin.
int dijkstra(map *m, city *src, city *dst, path *done, int *count);
void print_path(path *done, city *c);

#endif
