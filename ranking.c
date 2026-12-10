#include <stdlib.h>
#include "life.h"
#include "ranking.h"

t_colony *create_colony(int size, int x, int y) {
    // À compléter
    (void) size; (void) x; (void) y;
    return NULL;
}

void insert_sorted(t_ranking *r, t_colony *c) {
    // À compléter
    (void) r; (void) c;
}

int ranking_length(const t_colony *c) {
    // À compléter (récursif, sans boucle)
    (void) c;
    return 0;
}

void print_ranking(FILE *out, const t_ranking *r, int n) {
    // À compléter
    (void) out; (void) r; (void) n;
}

void free_ranking(t_ranking *r) {
    // À compléter
    (void) r;
}

t_ranking rank_colonies(const t_grid *g) {
    t_ranking r = {NULL};
    // À compléter
    (void) g;
    return r;
}

int remove_small(t_ranking *r, int min_size) {
    // À compléter
    (void) r; (void) min_size;
    return 0;
}
