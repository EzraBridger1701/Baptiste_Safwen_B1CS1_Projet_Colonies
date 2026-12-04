#include <stdio.h>
#include "grid.h"
#include "life.h"
#include "replay.h"

// Ce fichier vous appartient : utilisez-le pour essayer vos fonctions.
// Il n'est pas utilisé par les tests.
int main(void) {
    static t_grid g;

    if (!grid_load(&g, "patterns/glider.txt")) {
        printf("Impossible de charger patterns/glider.txt\n");
        return 1;
    }
    grid_print(&g);

    // Enregistre 100 générations, à regarder sur la page « Visualiser » du site.
    if (!replay_start("output/replay.txt", &g)) {
        printf("Impossible de créer output/replay.txt\n");
        return 1;
    }
    for (int generation = 0; generation < 100; generation++) {
        life_step(&g);
        replay_frame(&g);
    }
    replay_end();
    printf("Fichier output/replay.txt créé\n");
    return 0;
}
