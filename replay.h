#ifndef REPLAY_H
#define REPLAY_H

#include "grid.h"

// Enregistrement d'une simulation, à regarder sur la page « Visualiser » du site.
// Usage : replay_start, puis replay_frame après chaque étape, puis replay_end.

// Démarre un enregistrement à partir de l'état de g.
// Retourne 1 en cas de succès, 0 si le fichier ne peut pas être créé.
int replay_start(const char *filename, const t_grid *g);

// Enregistre l'état de g : seules les cellules qui ont changé sont écrites.
void replay_frame(const t_grid *g);

// Termine l'enregistrement et ferme le fichier.
void replay_end(void);

// À partir de la partie 3 : position de la fourmi, à indiquer avant replay_start
// et avant chaque replay_frame. direction : 0 = haut, 1 = droite, 2 = bas, 3 = gauche.
void replay_set_ant(int x, int y, int direction);

#endif
