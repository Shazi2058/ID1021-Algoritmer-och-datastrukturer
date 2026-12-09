#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <assert.h>

typedef struct heap {
    int *array;
    int size;       // number of elements in the heap
    int capacity;   // size of the array
} heap;

heap *create_heap(int capacity) {
    heap *h = malloc(sizeof(heap));
    h->array = malloc(capacity * sizeof(int));
    h->size = 0;
    h->capacity = capacity;
    return h;
}

void free_heap(heap *h) {
    free(h->array);
    free(h);
}

static void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// Add, put the value last and let it bubble up

void addHeap(heap *h, int v) {
    if (h->size == h->capacity) { // array is full, double it
        h->capacity *= 2;
        h->array = realloc(h->array, h->capacity * sizeof(int));
    }
    int i = h->size;
    h->array[i] = v;
    h->size++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h->array[parent] <= h->array[i]) // heap property holds, done
            break;
        swap(&h->array[parent], &h->array[i]);
        i = parent;
    }
}

// Sink, let the value at position i sink down. Returns how many levels it went down.

static int sink(heap *h, int i) {
    int depth = 0;
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left >= h->size) // no children
            break;
        int smallest = left; // pick the smaller child
        if (right < h->size && h->array[right] < h->array[left])
            smallest = right;
        if (h->array[i] <= h->array[smallest]) // heap property holds, done
            break;
        swap(&h->array[i], &h->array[smallest]);
        i = smallest;
        depth++;
    }
    return depth;
}

// Remove, take the root, move the last element to the root and let it sink

int removeHeap(heap *h) { // heap must not be empty
    int v = h->array[0];
    h->size--;
    h->array[0] = h->array[h->size];
    sink(h, 0);
    return v;
}

// Push, increment the root and let it sink. Returns the depth.

int push(heap *h, int incr) {
    h->array[0] += incr;
    return sink(h, 0);
}

// Correctness check
void check(heap *h) {
    for (int i = 1; i < h->size; i++)
        assert(h->array[(i - 1) / 2] <= h->array[i]);
}

void test() {
    heap *h = create_heap(4); // small on purpose, so the array has to grow
    for (int i = 0; i < 1000; i++)
        addHeap(h, rand() % 10001);
    check(h);
    for (int i = 0; i < 1000; i++) {
        push(h, 10 + rand() % 91);
        check(h);
    }
    int prev = -1;
    for (int i = 0; i < 1000; i++) {
        int v = removeHeap(h);
        assert(v >= prev);
        prev = v;
        check(h);
    }
    assert(h->size == 0);
    free_heap(h);
}

// Benchmark

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
           (t_stop->tv_sec - t_start->tv_sec) * 1000000000;
}

volatile int sink_value; // stops the compiler from removing the work

void fill(heap *h, int n) {
    for (int i = 0; i < n; i++)
        addHeap(h, rand() % 10001);
}

// Time for loop adds to a heap that holds n elements.
long time_add(int n, int loop) {
    heap *h = create_heap(n + loop); // room for everything, no resizing while timing
    fill(h, n);
    int *keys = malloc(loop * sizeof(int));
    for (int i = 0; i < loop; i++)
        keys[i] = rand() % 10001;

    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++)
        addHeap(h, keys[i]);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(keys);
    free_heap(h);
    return nano_seconds(&t_start, &t_stop);
}

// Time for loop removes. The heap starts with n + loop elements and ends with n.
long time_remove(int n, int loop) {
    heap *h = create_heap(n + loop);
    fill(h, n + loop);

    int sum = 0;
    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++)
        sum += removeHeap(h);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    sink_value = sum;
    free_heap(h);
    return nano_seconds(&t_start, &t_stop);
}

// Time for loop pushes (increment the root, then sink).
long time_push(int n, int loop) {
    heap *h = create_heap(n);
    fill(h, n);
    int *incr = malloc(loop * sizeof(int));
    for (int i = 0; i < loop; i++)
        incr[i] = 10 + rand() % 91;

    int sum = 0;
    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++)
        sum += push(h, incr[i]);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    sink_value = sum;
    free(incr);
    free_heap(h);
    return nano_seconds(&t_start, &t_stop);
}

// Time for loop times: remove the smallest, then add it again with the incremented value.
long time_remove_add(int n, int loop) {
    heap *h = create_heap(n);
    fill(h, n);
    int *incr = malloc(loop * sizeof(int));
    for (int i = 0; i < loop; i++)
        incr[i] = 10 + rand() % 91;

    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++) {
        int v = removeHeap(h);
        addHeap(h, v + incr[i]);
    }
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(incr);
    free_heap(h);
    return nano_seconds(&t_start, &t_stop);
}

// Depth statistics for push on a heap with 1023 elements.
void depth_statistics(int loop) {
    heap *h = create_heap(1023);
    fill(h, 1023);

    int min = INT_MAX, max = 0;
    long total = 0;
    for (int i = 0; i < loop; i++) {
        int d = push(h, 10 + rand() % 91);
        if (d < min) min = d;
        if (d > max) max = d;
        total += d;
    }
    printf("Push depth over %d pushes: min %d, max %d, average %.2f\n\n",
           loop, min, max, (double)total / loop);
    free_heap(h);
}

int main() {
    srand(time(NULL));
    test();

    depth_statistics(100000);

    int sizes[] = {1023, 4095, 16383, 65535};
    int loop = 10000;
    int k = 10;

    printf("%8s %12s %12s %12s %16s\n", "n", "add", "remove", "push", "remove + add");

    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        long add = LONG_MAX, rem = LONG_MAX, psh = LONG_MAX, ra = LONG_MAX;

        for (int i = 0; i < k; i++) { // keep the best of k runs
            long t;
            t = time_add(n, loop);
            if (t < add) add = t;
            t = time_remove(n, loop);
            if (t < rem) rem = t;
            t = time_push(n, loop);
            if (t < psh) psh = t;
            t = time_remove_add(n, loop);
            if (t < ra) ra = t;
        }

        printf("%8d %9.2f ns %9.2f ns %9.2f ns %13.2f ns\n", n,
               (double)add / loop, (double)rem / loop,
               (double)psh / loop, (double)ra / loop);
    }
    return 0;
}