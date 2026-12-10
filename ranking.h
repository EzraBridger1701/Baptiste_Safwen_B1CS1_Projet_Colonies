#ifndef RANKING_H
#define RANKING_H

#include <stdio.h>
#include "grid.h"

// Une colonie du classement : une cellule de la liste chaînée.
typedef struct s_colony {
    int size;                   // Nombre de cellules
    int x, y;                   // Première cellule rencontrée
    struct s_colony *next;      // Colonie suivante
} t_colony;

// Le classement : les colonies de la plus grande à la plus petite.
typedef struct {
    t_colony *head;             // Plus grande colonie, ou NULL
} t_ranking;

// Crée une colonie (next vaut NULL). Retourne NULL si l'allocation échoue.
t_colony *create_colony(int size, int x, int y);

// Insère c à sa place : tailles décroissantes, et après les colonies de même taille.
void insert_sorted(t_ranking *r, t_colony *c);

// Nombre de colonies à partir de c (récursif, sans boucle).
int ranking_length(const t_colony *c);

// Écrit les n premières colonies dans out, une par ligne : « 1. taille 5, en (8, 1) ».
void print_ranking(FILE *out, const t_ranking *r, int n);

// Libère toutes les colonies ; le classement redevient vide.
void free_ranking(t_ranking *r);

// Classement de toutes les colonies de g, mesurées avec colony_size.
t_ranking rank_colonies(const t_grid *g);

// Retire et libère les colonies de moins de min_size cellules. Retourne leur nombre.
int remove_small(t_ranking *r, int min_size);

#endif
