<div align="center">

# 🧠 ID1021 · Algorithms & Data Structures

### *Algoritmer och datastrukturer*
### Every core data structure, implemented from scratch in **C**, benchmarked, and analysed

<br>

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Algorithms](https://img.shields.io/badge/Algorithms-Big--O_Analysis-6A1B9A?style=for-the-badge)
![Data Structures](https://img.shields.io/badge/Data_Structures-14_Assignments-00897B?style=for-the-badge)
![Dijkstra](https://img.shields.io/badge/Dijkstra-44%2C000%C3%97_faster-F57C00?style=for-the-badge)
![KTH](https://img.shields.io/badge/KTH-Royal_Institute_of_Technology-1954A6?style=for-the-badge)

<br>

[Overview](#-overview) ·
[Learning Path](#-the-learning-path) ·
[Core Assignments](#-core-assignments-19) ·
[Higher-Grade Assignments](#-higher-grade-assignments-d--c--b--a) ·
[Highlights](#-highlights) ·
[Quick Start](#-quick-start) ·
[Author](#-author)

</div>

---

## ✨ Overview

This repository contains my solutions to **ID1021 – Algorithms and Data Structures** at **KTH Royal Institute of Technology**.

The idea behind the course is simple and powerful: *don't just use a data structure, build it, measure it, and explain why it behaves the way it does.* So every assignment follows the same loop:

```mermaid
flowchart LR
    A[🧩 Implement<br/>in plain C] --> B[⏱ Benchmark<br/>with nanosecond clocks]
    B --> C[📈 Plot & analyse<br/>growth with n]
    C --> D[📝 Report<br/>Big-O + conclusions]
    D --> A
```

**14 assignments · 14 written reports · no external libraries**: just C, `malloc`, and a lot of pointers.

---

## 🗺 The Learning Path

Each assignment builds on the previous one. Arrays lead to stacks, stacks to lists, lists to queues and trees, trees to hashing, and hashing to graphs and shortest paths.

```mermaid
flowchart TD
    A1[1 · Arrays<br/>& performance] --> A2[2 · Stacks<br/>RPN calculator]
    A1 --> A3[3 · Searching]
    A3 --> A4[4 · Sorting]
    A2 --> A5[5 · Linked lists]
    A5 --> A6[6 · Queues]
    A5 --> A7[7 · Binary trees]
    A4 --> A8[8 · Hash tables]
    A8 --> A9[9 · Graphs & DFS]
    A6 --> D[D · Array queue]
    A6 --> C[C · Breadth-first search]
    A7 --> C
    A9 --> A[A · Dijkstra]
    A --> B[B · Heaps & priority queues]
    B -.powers.-> A
```

---

## 📂 Repository Map

```text
ID1021-Algoritmer-och-datastrukturer
└── Assignments/
    ├── Assignment 1/    Arrays and performance
    ├── Assignment 2/    HP-35 calculator (stacks)
    ├── Assignment 3/    Search algorithms
    ├── Assignment 4/    Sorting algorithms
    ├── Assignment 5/    Linked lists
    ├── Assignment 6/    Queues (linked list)
    ├── Assignment 7/    Binary trees
    ├── Assignment 8/    Hash tables (zip codes)
    ├── Assignment 9/    Graphs: a train map
    ├── Assignment D/    Queues using an array
    ├── Assignment C/    Breadth-first search on a tree
    ├── Assignment B/    Heaps & priority queues
    ├── Assignment A/    Dijkstra's algorithm
    └── Test_Main/       Scratch space for experiments
```

Each folder holds the C source, any input data, and a **`Report/`** with the written analysis (PDF).

---

## 🧱 Core Assignments (1–9)

| # | Topic | What was built | Key takeaway | Report |
|:-:|---|---|---|:-:|
| **1** | **Arrays & performance** | Clock-accuracy test, random access, search, duplicate finder | Random access is **O(1)**, search **O(n)**, duplicate finding **O(n²)** | [📄](Assignments/Assignment%201/Report/Arrays_and_performance.pdf) |
| **2** | **Stacks · HP-35 calculator** | A **reverse-Polish-notation** calculator on a *static* and a *dynamic* (growing) stack | Static stacks overflow; dynamic stacks trade memory complexity for flexibility | [📄](Assignments/Assignment%202/Report/HP35___Calculator.pdf) |
| **3** | **Searching** | Unsorted, sorted, **binary** and **recursive binary** search | Linear search stays **O(n)** even when sorted; binary search drops to **O(log n)** | [📄](Assignments/Assignment%203/Report/%20Search%20Algorithms.pdf) |
| **4** | **Sorting** | **Selection**, **insertion** and **merge** sort | Selection and insertion are **O(n²)** (insertion hits **O(n)** on sorted input); merge sort is **O(n log n)** | [📄](Assignments/Assignment%204/Report/Performance_of_Sorting_Algorithms_on_n_sized_Array.pdf) |
| **5** | **Linked lists** | `add`, `remove`, `length`, `find`, `append`, plus a list-backed stack | `append` is **O(n)**; list-based push/pop are **O(1)** with no resizing | [📄](Assignments/Assignment%205/Report/Linked_Lists.pdf) |
| **6** | **Queues** | FIFO queue on a linked list, then an **improved** version with head *and* tail pointers | The tail pointer turns `enqueue` from **O(n)** into **O(1)** | [📄](Assignments/Assignment%206/Report/Queues.pdf) |
| **7** | **Binary trees** | `add`, `lookup`, and an in-order **print using an explicit stack** (no recursion) | Lookup is **O(log n)** on average and **O(n)** in the degenerate worst case | [📄](Assignments/Assignment%207/Report/Trees.pdf) |
| **8** | **Hash tables** | 9,675 Swedish zip codes stored as array → binary search → direct index → **hash table with buckets** | Direct access is **O(1)** but wastes ~90 % of the memory; hashing gets the speed *without* the waste | [📄](Assignments/Assignment%208/Report/Hash_Tables.pdf) |
| **9** | **Graphs** | A **train map** of Swedish cities stored in a hash table, with a **depth-first** shortest-path search | Naïve DFS re-explores the same cities, which motivates Assignment A | [📄](Assignments/Assignment%209/Report/Graph.pdf) |

---

## 🏆 Higher-Grade Assignments (D · C · B · A)

| Grade | Topic | What was built | Key takeaway | Report |
|:-:|---|---|---|:-:|
| **D** | **Array-based queue** | Circular buffer with **wrap-around** and automatic **doubling** when full | `enqueue`/`dequeue` are **O(1)** apart from the occasional **O(n)** resize | [📄](Assignments/Assignment%20D%20/Report/Queues_using_Array.pdf) |
| **C** | **Breadth-first search** | Level-order BFS on a binary tree using a queue, plus a **lazy sequence** (`next()`) that yields one node at a time | A queue turns a tree into a level-by-level stream | [📄](Assignments/Assignment%20C/Report/Breadth_First_Search__on_a_tree.pdf) |
| **B** | **Heaps & priority queues** | Priority queue as an unsorted list, a sorted list, a **linked heap**, and an **array heap** | Heaps give **O(log n)** for both `add` and `remove`; the array heap is **6–14× faster** at `add` and **2–4× faster** at `remove` than the linked heap | [📄](Assignments/Assignment%20B/A_heap_or_priority_queue.pdf) |
| **A** | **Dijkstra's algorithm** | Shortest paths over a hash-table graph, driven by the array heap | On the Swedish map Malmö → Kiruna is about **44,000× faster** than the old search; on a 139-city European map Dijkstra answers in **~2.4 µs** while the old search was still running after 20 s | [📄](Assignments/Assignment%20A/Dijkstra_to_our_rescue_in_C.pdf) |

---

## 🌟 Highlights

### 🚆 From brute force to Dijkstra
Assignment 9's search tried path after path and had no memory of where it had been. Assignment A fixes this by combining **three earlier assignments** into one system:

```mermaid
flowchart LR
    H[Assignment 8<br/>hash table<br/>city lookup] --> D
    G[Assignment 9<br/>graph of cities<br/>and connections] --> D
    P[Assignment B<br/>array heap<br/>priority queue] --> D
    D{{Dijkstra}} --> R[Shortest route<br/>in microseconds]
```

The `done` array records the first, and therefore shortest, arrival at each city, so nothing is ever explored twice. The result is **O(n log n)** on a sparse map instead of exponential time.

### 🔢 The power of the heap
Assignment B implements the *same* priority-queue interface four different ways and measures them head to head. It is a hands-on demonstration that **the choice of data structure changes the complexity class**, and that even at equal Big-O, avoiding `malloc`/`free` (the array heap) gives a large constant-factor win.

### 🧮 Hashing, tuned empirically
In Assignment 8 the hash modulus was chosen by **measuring collisions** across thousands of candidate values. The experiment disproved the intuition that *larger is better*: **prime moduli** collided far less, and **17389** was selected.

### ⏱ Measuring honestly
Assignment 1 starts by asking *"how accurate is the clock?"* The finding that some operations finish faster than the clock can resolve shaped how every later benchmark was designed, with repeated runs and averaging rather than single timings.

---

## 🚀 Quick Start

All programs are plain C with the standard library only. Any C compiler works (`clang`, `gcc`).

### Single-file assignments

```bash
cd "Assignments/Assignment 3"
clang -O2 Binary_Search.c -o Binary_Search
./Binary_Search
```

Assignments 1–6, 8, 9, B and D are built the same way: one `.c` file per program.

### Assignments with headers

```bash
cd "Assignments/Assignment 7"
clang -O2 Trees.c -o Trees && ./Trees          # uses Trees.h and dynamic_stack.h

cd "../Assignment C"
clang -O2 Breadth_First_Search.c -o bfs && ./bfs   # uses Breadth_First_Search.h
```

### Dijkstra (multi-file)

```bash
cd "Assignments/Assignment A"
clang -O2 dijkstra.c graph.c pq.c -o dijkstra

./dijkstra europe.csv          # fast: Dijkstra only
./dijkstra europe.csv old      # also run the old exhaustive search (slow!)
./dijkstra MAP.csv old         # the 52-city Swedish map
```

> ⚠️ The `old` search on `europe.csv` can run for a very long time, which is exactly the point of the assignment.

---

## 🧰 Tech Stack

| | |
|---|---|
| **Language** | C (standard library only) |
| **Timing** | `clock_gettime(CLOCK_MONOTONIC)`, nanosecond resolution |
| **Data** | `zip_codes.csv` (9,675 Swedish zip codes) · `MAP.csv` (Swedish rail map) · `europe.csv` (139 cities, 205 routes) |
| **Concepts** | Big-O analysis · amortised cost · pointers & manual memory management · recursion vs. explicit stacks · hashing · graph search |

---

## 👤 Author

**Muhammad Shahwaiz Abbasi**: KTH, spring term 2026

All code, benchmarks and reports in this repository are my own work for the course.

---

## 🎓 Academic Integrity

This repository documents coursework for **ID1021** at KTH and is shared as a portfolio and reference. If you are a current student, please use it for inspiration only and follow your course's collaboration and plagiarism rules.

<div align="center">

<br>

**Made with ☕, `malloc` and a lot of `free` at KTH**

</div>
