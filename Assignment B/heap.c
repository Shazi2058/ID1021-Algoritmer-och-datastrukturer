#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <assert.h>

typedef struct node {
    int value;
    int size; // number of nodes in this sub tree including this one
    struct node *left;
    struct node *right;
} node;

typedef struct heap {
    node *root;
} heap;

static int size_of(node *n) {
    return n == NULL ? 0 : n->size;
}

static node *new_node(int v) {
    node *n = malloc(sizeof(node));
    n->value = v;
    n->size = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

// Add
static node *add_node(node *n, int v) {
    if (n == NULL) // empty tree so create a new node
        return new_node(v);
    n->size++;
    if (v < n->value) { // the smaller value stays here and the bigger one goes down
        int tmp = n->value;
        n->value = v;
        v = tmp;
    }
    if (size_of(n->left) <= size_of(n->right)) // go down the branch with fewest nodes
        n->left = add_node(n->left, v);
    else
        n->right = add_node(n->right, v);
    return n;
}

void addHeap(heap *hp, int v) {
    hp->root = add_node(hp->root, v);
}

// Remove

static int remove_node(node **np) {
    node *n = *np;
    int v = n->value;
    if (n->left == NULL && n->right == NULL) { // a leaf so just remove it
        free(n);
        *np = NULL;
        return v;
    }
    node **child; // promote the child with the smallest value
    if (n->left == NULL)
        child = &n->right;
    else if (n->right == NULL)
        child = &n->left;
    else
        child = (n->left->value < n->right->value) ? &n->left : &n->right;
    n->value = remove_node(child); // the child gives up its value and refills itself
    n->size--;
    return v;
}

int removeHeap(heap *hp) { // heap must not be empty
    return remove_node(&hp->root);
}

// Push increment the root then sink
int push(heap *hp, int increment) {
    node *n = hp->root; 
    n->value = n->value + increment;
    int depth = 0;
    while (1) {
        node *c;
        if (n->left == NULL && n->right == NULL) // a leaf nothing more to do
            break;
        if (n->left == NULL) // only right child exists
            c = n->right;
        else if (n->right == NULL) // only left child exists
            c = n->left;
        else{
          if (n->left->value < n->right->value) // both children exist so pick the smaller one
              c = n->left;
          else
              c = n->right;
        }
        if (c->value >= n->value) // If the heap property is satisfied then we are done
            break;
        int tmp = n->value; // swap values with the smaller child
        n->value = c->value;
        c->value = tmp;
        n = c;
        depth++;
    }
    return depth;
}

void free_node(node *n) {
    if (n == NULL)
        return;
    free_node(n->left);
    free_node(n->right);
    free(n);
}

// Correctness check returns the size of the sub tree.
int check(node *n) {
    if (n == NULL)
        return 0;
    if (n->left != NULL)
        assert(n->left->value >= n->value);
    if (n->right != NULL)
        assert(n->right->value >= n->value);
    int s = 1 + check(n->left) + check(n->right);
    assert(s == n->size);
    return s;
}

int height(node *n) {
    if (n == NULL)
        return 0;
    int l = height(n->left), r = height(n->right);
    return 1 + (l > r ? l : r);
}

void test() {
    heap h = {NULL};
    for (int i = 0; i < 1000; i++)
        addHeap(&h, rand() % 10001);
    check(h.root);
    for (int i = 0; i < 1000; i++) {
        push(&h, 10 + rand() % 91);
        check(h.root);
    }
    int prev = -1;
    for (int i = 0; i < 1000; i++) {
        int v = removeHeap(&h);
        assert(v >= prev);
        prev = v;
        check(h.root);
    }
    assert(h.root == NULL);
}

// Benchmark

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
           (t_stop->tv_sec - t_start->tv_sec) * 1000000000;
}

volatile int sink; // stops the compiler from removing the work

void fill(heap *h, int n) {
    for (int i = 0; i < n; i++)
        addHeap(h, rand() % 10001);
}

// Time for loop adds to a heap that holds n elements.
long time_add(int n, int loop) {
    heap h = {NULL};
    fill(&h, n);
    int *keys = malloc(loop * sizeof(int));
    for (int i = 0; i < loop; i++)
        keys[i] = rand() % 10001;

    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++)
        addHeap(&h, keys[i]);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(keys);
    free_node(h.root);
    return nano_seconds(&t_start, &t_stop);
}

// Time for loop removes. The heap starts with n + loop elements and ends with n.
long time_remove(int n, int loop) {
    heap h = {NULL};
    fill(&h, n + loop);

    int sum = 0;
    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++)
        sum += removeHeap(&h);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    sink = sum;
    free_node(h.root);
    return nano_seconds(&t_start, &t_stop);
}

// Time for loop pushes (increment the root, then sink).
long time_push(int n, int loop) {
    heap h = {NULL};
    fill(&h, n);
    int *incr = malloc(loop * sizeof(int));
    for (int i = 0; i < loop; i++)
        incr[i] = 10 + rand() % 91;

    int sum = 0;
    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++)
        sum += push(&h, incr[i]);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    sink = sum;
    free(incr);
    free_node(h.root);
    return nano_seconds(&t_start, &t_stop);
}

// Time for loop times: remove the smallest, then add it again with the incremented value.
long time_remove_add(int n, int loop) {
    heap h = {NULL};
    fill(&h, n);
    int *incr = malloc(loop * sizeof(int));
    for (int i = 0; i < loop; i++)
        incr[i] = 10 + rand() % 91;

    struct timespec t_start, t_stop;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++) {
        int v = removeHeap(&h);
        addHeap(&h, v + incr[i]);
    }
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(incr);
    free_node(h.root);
    return nano_seconds(&t_start, &t_stop);
}

// Depth statistics for push on a heap with 1023 elements.
void depth_statistics(int loop) {
    heap h = {NULL};
    fill(&h, 1023);

    int min = INT_MAX, max = 0;
    long total = 0;
    for (int i = 0; i < loop; i++) {
        int d = push(&h, 10 + rand() % 91);
        if (d < min) min = d;
        if (d > max) max = d;
        total += d;
    }
    printf("Height of the heap: %d levels\n", height(h.root));
    printf("Push depth over %d pushes: min %d, max %d, average %.2f\n\n",
           loop, min, max, (double)total / loop);
    free_node(h.root);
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