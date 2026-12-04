#include <stdio.h>
#include <string.h>
#include "grid.h"

// Ramène v dans [0, n[, y compris quand v est négatif.
static int wrap(int v, int n) {
    return ((v % n) + n) % n;
}

void grid_init(t_grid *g, int w, int h) {
    memset(g, 0, sizeof(*g));
    g->w = w;
    g->h = h;
}

int grid_load(t_grid *g, const char *filename) {
    char line[MAX_W + 3];
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return 0;
    }
    grid_init(g, 0, 0);
    while (fgets(line, sizeof(line), f) != NULL) {
        int len = (int) strcspn(line, "\r\n");
        if (len == 0) {
            continue;
        }
        if (g->h == MAX_H || len > MAX_W || (g->h > 0 && len != g->w)) {
            fclose(f);
            return 0;
        }
        g->w = len;
        for (int x = 0; x < len; x++) {
            if (line[x] != '.' && line[x] != '#') {
                fclose(f);
                return 0;
            }
            g->cells[g->h][x] = line[x] == '#';
        }
        g->h++;
    }
    fclose(f);
    return g->h > 0;
}

void grid_print(const t_grid *g) {
    for (int y = 0; y < g->h; y++) {
        for (int x = 0; x < g->w; x++) {
            putchar(g->cells[y][x] ? '#' : '.');
        }
        putchar('\n');
    }
}

int grid_get(const t_grid *g, int x, int y) {
    return g->cells[wrap(y, g->h)][wrap(x, g->w)];
}

void grid_set(t_grid *g, int x, int y, int value) {
    g->cells[wrap(y, g->h)][wrap(x, g->w)] = value;
}
