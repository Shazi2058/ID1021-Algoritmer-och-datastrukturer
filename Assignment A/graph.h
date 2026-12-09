#ifndef GRAPH_H
#define GRAPH_H

#define MOD 211      // prime, a bit bigger than the number of cities (139)
#define BUFFER 200

typedef struct connection connection;
typedef struct city city;
typedef struct map map;

struct city {
    char *name;
    int id;               // 0..n-1, used as index in the done array
    connection *first;    // linked list of neighbours
    city *next;           // next city in the same hash bucket
};

struct connection {
    city *destination_city;
    int time;
    connection *next;
};

struct map {
    city **table;         // hash table (name -> city)
    city **by_id;         // array (id -> city)
    int n;                // number of cities
    int capacity;
};

map *graph(char *file);
city *lookup(map *m, char *name);      // finds or creates
city *find_city(map *m, char *name);   // finds, NULL if missing
void connect(city *src, city *dst, int time);
int hash(char *name, int mod);

#endif
