#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <assert.h>

typedef struct cell {
    int value;
    struct cell *next;
} cell;

typedef struct list {
    cell *head;
} list;

// Create a new cell with value v and next pointer next
static cell *new_cell(int v, cell *next) {
    cell *c = malloc(sizeof(cell));
    c->value = v;
    c->next = next;
    return c;
}

// Unsorted list

// Add 
void addUnsorted(list *l, int v) {
    l->head = new_cell(v, l->head); // add to front
}

// Remove
int removeUnsorted(list *l) {
    cell **min = &l->head; // find the cell with the smallest value
    for (cell **p = &l->head; *p != NULL; p = &(*p)->next) {
        if ((*p)->value < (*min)->value)
            min = p;
    }
    cell *c = *min; // remove the cell from the list
    int v = c->value; 
    *min = c->next;
    free(c); // free the cell
    return v; // return the value
}

// Sorted list

void addSorted(list *l, int v) {
    cell **p = &l->head; // pointer to pointer to the current cell
    while (*p != NULL && (*p)->value < v) // walk to the right place
        p = &(*p)->next; // pointer to pointer to the next cell
    *p = new_cell(v, *p); // insert new cell before *p
}

int removeSorted(list *l) { // list must not be empty
    cell *c = l->head; // the smallest is always first
    int v = c->value;
    l->head = c->next; // remove the first cell
    free(c);
    return v;
}

// Benchmark 

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
           (t_stop->tv_sec - t_start->tv_sec) * 1000000000;
}

volatile int sink; // stops the compiler from removing the work

int cmp_desc(const void *a, const void *b) {
    return *(const int *)b - *(const int *)a;
}

void free_list(list *l) {
    while (l->head != NULL) {
        cell *c = l->head;
        l->head = c->next;
        free(c);
    }
}

// Fill a list with n random values. The values are added from largest to smallest, so addSorted never has to walk and filling stays fast for both versions.
void fill(list *l, void (*add)(list *, int), int n) {
    int *data = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
        data[i] = rand() % 100000;
    qsort(data, n, sizeof(int), cmp_desc);
    for (int i = 0; i < n; i++)
        add(l, data[i]);
    free(data);
}

// Time for loop adds to a list that already holds n elements.
long time_add(void (*add)(list *, int), int n, int loop) {
    list l = {NULL};
    fill(&l, add, n);

    int *keys = malloc(loop * sizeof(int));
    for (int i = 0; i < loop; i++)
        keys[i] = rand() % 100000;

    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++)
        add(&l, keys[i]);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(keys);
    free_list(&l);
    return nano_seconds(&t_start, &t_stop);
}

// Time for loop removes. The list starts with n + loop elements and ends with n,
// so there are always enough elements to remove.
long time_remove(void (*add)(list *, int), int (*rem)(list *), int n, int loop) {
    list l = {NULL};
    fill(&l, add, n + loop);

    int sum = 0;
    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++)
        sum += rem(&l);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    sink = sum;
    free_list(&l);
    return nano_seconds(&t_start, &t_stop);
}

// Quick correctness check, values must come out smallest first.
void test(void (*add)(list *, int), int (*rem)(list *)) {
    list l = {NULL};
    int in[] = {5, 3, 9, 1, 7, 3};
    for (int i = 0; i < 6; i++)
        add(&l, in[i]);
    int prev = -1;
    for (int i = 0; i < 6; i++) {
        int v = rem(&l);
        assert(v >= prev);
        prev = v;
    }
    assert(l.head == NULL);
}

int main() {
    srand(time(NULL));

    test(addUnsorted, removeUnsorted);
    test(addSorted, removeSorted);

    int sizes[] = {1000, 2000, 4000, 8000, 16000, 32000};
    int slow = 100;     // O(n) operations take microseconds, 100 is enough
    int fast = 10000;   // O(1) operations take nanoseconds, so we need many more to get above the timer resolution
    int k = 10;

    printf("%8s %16s %16s %16s %16s\n", "n", "Unsorted add", "Unsorted remove", "Sorted add", "Sorted remove");

    for (int s = 0; s < 6; s++) {
        int n = sizes[s];
        long unsorted_add = LONG_MAX;
        long unsorted_rem = LONG_MAX;
        long sorted_add = LONG_MAX;
        long sorted_rem = LONG_MAX;

        for (int i = 0; i < k; i++) { // keep the best of k runs
            long t;
            t = time_add(addUnsorted, n, fast);
            if (t < unsorted_add) {
              unsorted_add = t;
            }
            t = time_remove(addUnsorted, removeUnsorted, n, slow);
            if (t < unsorted_rem){
              unsorted_rem = t;
            }
            t = time_add(addSorted, n, slow);
            if (t < sorted_add){
              sorted_add = t;
            }
            t = time_remove(addSorted, removeSorted, n, fast);
            if (t < sorted_rem){
              sorted_rem = t;
            }
        }

        printf("%8d %13.2f ns %13.2f ns %13.2f ns %13.2f ns\n", n,
               (double)unsorted_add / fast, (double)unsorted_rem / slow,
               (double)sorted_add / slow, (double)sorted_rem / fast);
    }
    return 0;
}