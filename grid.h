#ifndef GRID_H
#define GRID_H

#define MAX_W 200
#define MAX_H 200

typedef struct {
    int w;                      // Largeur (nombre de colonnes)
    int h;                      // Hauteur (nombre de lignes)
    int cells[MAX_H][MAX_W];    // cells[y][x] : 0 = morte, 1 = vivante
} t_grid;

// Initialise une grille w x h de cellules mortes.
void grid_init(t_grid *g, int w, int h);

// Charge une grille depuis un fichier texte (. = morte, # = vivante).
// Retourne 1 en cas de succès, 0 sinon.
int grid_load(t_grid *g, const char *filename);

// Affiche la grille dans le terminal.
void grid_print(const t_grid *g);

// Lecture et écriture d'une cellule. La grille est refermée sur elle-même :
// x et y peuvent sortir de la grille, ils sont ramenés de l'autre côté.
int grid_get(const t_grid *g, int x, int y);
void grid_set(t_grid *g, int x, int y, int value);

#endif
