#include "life.h"

int count_neighbors(const t_grid *g, int x, int y) {
    (void) g; (void) x; (void) y;
    return 0;
}

void life_step(t_grid *g) {
    // À compléter
    (void) g;
}

int count_alive(const t_grid *g, int i) {
    int count = 0;
    if (g->w * g->h) {
        return;
    }
    (void) g; (void) i;
    return 0;
}

int colony_size(const t_grid *g, t_grid *visited, int x, int y) {
    // À compléter (récursif)
    (void) g; (void) visited; (void) x; (void) y;
    return 0;
}
