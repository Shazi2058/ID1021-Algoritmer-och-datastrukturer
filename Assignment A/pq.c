#include <stdlib.h>
#include "pq.h"

pq *pq_new(int capacity) {
    pq *q = malloc(sizeof(pq));
    q->array = malloc(capacity * sizeof(path));
    q->size = 0;
    q->capacity = capacity;
    return q;
}

bool pq_empty(pq *q) { return q->size == 0; }

void pq_free(pq *q) {
    free(q->array);
    free(q);
}

static void swap(path *a, path *b) {
    path t = *a;
    *a = *b;
    *b = t;
}

// Add: put last, then bubble up while smaller than the parent.
void pq_add(pq *q, path p) {
    if (q->size == q->capacity) {          // full, so double the array
        q->capacity *= 2;
        q->array = realloc(q->array, q->capacity * sizeof(path));
    }
    int i = q->size;
    q->array[i] = p;
    q->size++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (q->array[parent].dist <= q->array[i].dist)
            break;
        swap(&q->array[parent], &q->array[i]);
        i = parent;
    }
}

// Remove: take the root, move the last element to the root, then sink it.
path pq_remove(pq *q) {
    path top = q->array[0];
    q->size--;
    q->array[0] = q->array[q->size];
    int i = 0;
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left >= q->size)
            break;
        int smallest = left;
        if (right < q->size && q->array[right].dist < q->array[left].dist)
            smallest = right;
        if (q->array[i].dist <= q->array[smallest].dist)
            break;
        swap(&q->array[i], &q->array[smallest]);
        i = smallest;
    }
    return top;
}
