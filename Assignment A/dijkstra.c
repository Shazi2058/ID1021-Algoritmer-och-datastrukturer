#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include "dijkstra.h"

// Dijkstra 

int dijkstra(map *m, city *src, city *dst, path *done, int *count) {
    for (int i = 0; i < m->n; i++) { // initialize done array
        done[i].city = NULL;
        done[i].prev = NULL;
        done[i].dist = -1;
    }
    *count = 0;

    pq *q = pq_new(64); 
    pq_add(q, (path){src, NULL, 0}); // start with the source city

    int result = -1;
    while (!pq_empty(q)) { // while there are paths to explore
        path p = pq_remove(q);
        if (done[p.city->id].city != NULL) // already have a shortest path here
            continue;
        done[p.city->id] = p; // first time then it's the shortest path
        (*count)++;
        if (p.city == dst) {
            result = p.dist;
            break;
        }
        for (connection *c = p.city->first; c != NULL; c = c->next) {
            if (done[c->destination_city->id].city == NULL)
                pq_add(q, (path){c->destination_city, p.city, p.dist + c->time});
        }
    }
    pq_free(q);
    return result;
}

void print_path(path *done, city *c) {
    path p = done[c->id];
    if (p.prev != NULL) {
        print_path(done, p.prev);
        printf(" -> ");
    }
    printf("%s", c->name);
}

// Old solution from the graph assignment 

bool loop(city **path_arr, int k, city *dest) {
    for (int i = 0; i < k; i++)
        if (path_arr[i] == dest)
            return true;
    return false;
}

int search_dynamic(city *from, city *to, city **path_arr, int k, int current_time, int *best) {
    if (from == to) {
        if (current_time < *best)
            *best = current_time;
        return current_time;
    }
    if (current_time >= *best)
        return -1;
    path_arr[k] = from;
    int sofar_best = -1;
    for (connection *nxt = from->first; nxt != NULL; nxt = nxt->next) {
        if (!loop(path_arr, k, nxt->destination_city)) {
            int result = search_dynamic(nxt->destination_city, to, path_arr, k + 1,
                                        current_time + nxt->time, best);
            if (result != -1 && (sofar_best == -1 || result < sofar_best))
                sofar_best = result;
        }
    }
    return sofar_best;
}

// Benchmarks 

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_sec - t_start->tv_sec) * 1000000000L +
           (t_stop->tv_nsec - t_start->tv_nsec);
}

// Average time (ns) of one Dijkstra search. Best of 10 runs, each with reps repetitions.
double bench_dijkstra(map *m, city *from, city *to, path *done, int reps) {
    long best = LONG_MAX;
    int count;
    for (int run = 0; run < 10; run++) {
        struct timespec t0, t1;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        for (int i = 0; i < reps; i++)
            dijkstra(m, from, to, done, &count);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        long t = nano_seconds(&t0, &t1);
        if (t < best) best = t;
    }
    return (double)best / reps;
}

// Time (ns) of the old search. Best of runs runs.
double bench_old(city *from, city *to, int runs) {
    long best = LONG_MAX;
    for (int run = 0; run < runs; run++) {
        city *arr[200];
        int b = INT_MAX;
        struct timespec t0, t1;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        search_dynamic(from, to, arr, 0, 0, &b);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        long t = nano_seconds(&t0, &t1);
        if (t < best) best = t;
    }
    return (double)best;
}

int main(int argc, char *argv[]) {
    char *file = argc > 1 ? argv[1] : "europe.csv";
    bool run_old = argc > 2 && strcmp(argv[2], "old") == 0; // old search is slow, so it is optional

    map *m = graph(file);
    if (m == NULL) return 1;
    path *done = malloc(m->n * sizeof(path));
    int count;
    printf("Loaded %d cities from %s\n\n", m->n, file);

    // One route printed 
    city *a = find_city(m, "Malmö");
    city *b = find_city(m, "Stockholm");
    if (a && b) {
        int d = dijkstra(m, a, b, done, &count);
        printf("Malmö -> Stockholm: %d min, %d entries in done\n", d, count);
        print_path(done, b);
        printf("\n\n");
    }

    // Dijkstra against the old search 
    char *routes[][2] = {{"Malmö", "Göteborg"}, {"Malmö", "Stockholm"}, {"Malmö", "Kiruna"}};
    printf("%-10s %-10s %7s %6s %12s %14s\n", "From", "To", "Minutes", "Done", "Dijkstra(us)", "Old search(ms)");
    for (int i = 0; i < 3; i++) {
        city *f = find_city(m, routes[i][0]);
        city *t = find_city(m, routes[i][1]);
        if (!f || !t) continue;
        int d = dijkstra(m, f, t, done, &count);
        double t_new = bench_dijkstra(m, f, t, done, 1000);
        printf("%-10s %-10s %7d %6d %12.2f ", routes[i][0], routes[i][1], d, count, t_new / 1e3);
        if (run_old)
            printf("%14.2f\n", bench_old(f, t, 3) / 1e6);
        else
            printf("%14s\n", "(not run)");
    }

    // Twelve European cities from one origin 
    city *origin = find_city(m, "Stockholm");
    if (origin && find_city(m, "Paris")) {
        char *targets[] = {"Hamburg", "Berlin", "Paris", "Lyon", "Madrid", "Barcelona", "Rom", "Florens", "Warsawa", "Hannover", "Dijon", "Valencia"};
        printf("\nFrom Stockholm:\n%-12s %8s %8s %10s\n", "To", "Minutes", "Done", "Time (us)");
        for (int i = 0; i < 12; i++) {
            city *t = find_city(m, targets[i]);
            int d = dijkstra(m, origin, t, done, &count);
            if (d < 0) { printf("%-12s %8s\n", targets[i], "no path"); continue; }
            double ns = bench_dijkstra(m, origin, t, done, 10000);
            printf("%-12s %8d %8d %10.2f\n", targets[i], d, count, ns / 1e3);
        }
        // Paths to all cities at once 
        dijkstra(m, origin, NULL, done, &count);
        double ns = bench_dijkstra(m, origin, NULL, done, 10000);
        printf("\nAll cities from Stockholm: done = %d of %d, %.2f us\n", count, m->n, ns / 1e3);
    }
    return 0;
}
