#include "grid.h"

int count_neighbors(const t_grid *g, int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            count += grid_get(g, x + dx, y + dy);
        }
    }
    return count;
}

void life_step(t_grid *g) {
    t_grid next;
    grid_init(&next, g->w, g->h);

    for (int y = 0; y < g->h; y++) {
        for (int x = 0; x < g->w; x++) {
            int n = count_neighbors(g, x, y);
            if (grid_get(g, x, y) == 1) {
                grid_set(&next, x, y, (n == 2 || n == 3) ? 1 : 0);
            } else {
                grid_set(&next, x, y, (n == 3) ? 1 : 0);
            }
        }
    }
    *g = next;
}

int count_alive(const t_grid *g, int i) {
    if (i >= g->w * g->h) {
        return 0;
    }
    return grid_get(g, i % g->w, i / g->w) + count_alive(g, i + 1);
}

int colony_size(const t_grid *g, t_grid *visited, int x, int y) {

    if (grid_get(g, x, y) == 0 || grid_get(visited, x, y) == 1) {
        return 0;
    }
    grid_set(visited, x, y, 1);

    int size = 1;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            size += colony_size(g, visited, x + dx, y + dy);
        }
    }
    return size;
}