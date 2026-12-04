#include <stdio.h>
#include "replay.h"

// Format du fichier (texte, une image par ligne) :
//   colonies-replay 1
//   largeur hauteur [x y direction de la fourmi]
//   les lignes de la grille de départ (. = morte, # = vivante)
//   puis, pour chaque image : [@x,y,direction] suivi des cellules qui changent (x,y).

#define MAX_BYTES (20L * 1024 * 1024)  // garde-fou : une boucle infinie ne remplit pas le disque

static FILE *file = NULL;
static t_grid previous;
static int has_ant = 0, ant_x, ant_y, ant_direction;

void replay_set_ant(int x, int y, int direction) {
    has_ant = 1;
    ant_x = x;
    ant_y = y;
    ant_direction = direction;
}

int replay_start(const char *filename, const t_grid *g) {
    file = fopen(filename, "w");
    if (file == NULL) {
        return 0;
    }
    fprintf(file, "colonies-replay 1\n%d %d", g->w, g->h);
    if (has_ant) {
        fprintf(file, " %d %d %d", ant_x, ant_y, ant_direction);
    }
    fputc('\n', file);
    for (int y = 0; y < g->h; y++) {
        for (int x = 0; x < g->w; x++) {
            fputc(g->cells[y][x] ? '#' : '.', file);
        }
        fputc('\n', file);
    }
    previous = *g;
    return 1;
}

void replay_frame(const t_grid *g) {
    if (file == NULL) {
        return;
    }
    if (ftell(file) > MAX_BYTES) {
        printf("Enregistrement arrêté : le fichier dépasse 20 Mo.\n");
        replay_end();
        return;
    }
    if (has_ant) {
        fprintf(file, "@%d,%d,%d ", ant_x, ant_y, ant_direction);
    }
    for (int y = 0; y < g->h; y++) {
        for (int x = 0; x < g->w; x++) {
            if (g->cells[y][x] != previous.cells[y][x]) {
                fprintf(file, "%d,%d ", x, y);
                previous.cells[y][x] = g->cells[y][x];
            }
        }
    }
    fputc('\n', file);
}

void replay_end(void) {
    if (file != NULL) {
        fclose(file);
        file = NULL;
    }
    has_ant = 0;
}
