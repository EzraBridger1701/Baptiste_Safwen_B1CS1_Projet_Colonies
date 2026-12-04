#ifndef LIFE_H
#define LIFE_H

#include "grid.h"

// Nombre de cellules vivantes parmi les 8 voisines de (x, y).
int count_neighbors(const t_grid *g, int x, int y);

// Remplace le contenu de g par la génération suivante.
void life_step(t_grid *g);

// Nombre de cellules vivantes parmi les cellules numérotées de i à la dernière.
int count_alive(const t_grid *g, int i);

// Nombre de cellules de la colonie contenant (x, y) qui n'ont pas encore été visitées.
int colony_size(const t_grid *g, t_grid *visited, int x, int y);

#endif
