#include <string.h>
#include "unity.h"
#include "grid.h"
#include "life.h"

static t_grid g, visited, before;

static void build(t_grid *t, const char *rows[], int h) {
    grid_init(t, (int) strlen(rows[0]), h);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < t->w; x++) {
            t->cells[y][x] = rows[y][x] == '#';
        }
    }
}

static void assert_rows(const t_grid *t, const char *rows[], int h) {
    TEST_ASSERT_EQUAL_INT((int) strlen(rows[0]), t->w);
    TEST_ASSERT_EQUAL_INT(h, t->h);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < t->w; x++) {
            TEST_PLACE(x, y);
            TEST_ASSERT_EQUAL_INT(rows[y][x] == '#', t->cells[y][x]);
        }
    }
}

static const char *EXAMPLE[] = {
    "............", ".##.....#...", ".##....###..", ".........#..", "............"
};

// --- count_neighbors ---------------------------------------------------------

static void test_neighbors_example(void) {
    TEST_HINT("compter les voisines vivantes d'une cellule", "parcourez-vous bien les 8 cases autour de (x, y) ?");
    build(&g, EXAMPLE, 5);
    TEST_ASSERT_EQUAL_INT(4, count_neighbors(&g, 8, 2));
    TEST_ASSERT_EQUAL_INT(3, count_neighbors(&g, 1, 1));
    TEST_ASSERT_EQUAL_INT(1, count_neighbors(&g, 0, 0));
    TEST_ASSERT_EQUAL_INT(0, count_neighbors(&g, 5, 0));
}

static void test_neighbors_ignores_the_cell_itself(void) {
    TEST_HINT("ne pas compter la cellule elle-même", "que se passe-t-il quand le décalage vaut (0, 0) ?");
    const char *rows[] = {".....", ".....", "..#..", ".....", "....."};
    build(&g, rows, 5);
    TEST_ASSERT_EQUAL_INT(0, count_neighbors(&g, 2, 2));
    TEST_ASSERT_EQUAL_INT(1, count_neighbors(&g, 1, 1));
}

static void test_neighbors_all_alive(void) {
    TEST_HINT("trouver 8 voisines quand tout est vivant", "votre parcours couvre-t-il aussi les diagonales ?");
    const char *rows[] = {"#####", "#####", "#####", "#####", "#####"};
    build(&g, rows, 5);
    TEST_ASSERT_EQUAL_INT(8, count_neighbors(&g, 2, 2));
    TEST_ASSERT_EQUAL_INT(8, count_neighbors(&g, 0, 0));
}

static void test_neighbors_wraps_around_edges(void) {
    TEST_HINT("compter les voisines de l'autre côté du bord", "qui gère la fermeture de la grille dans le code fourni ?");
    const char *rows[] = {".....", ".....", "....#", ".....", "#...."};
    build(&g, rows, 5);
    TEST_ASSERT_EQUAL_INT(1, count_neighbors(&g, 0, 2));
    TEST_ASSERT_EQUAL_INT(1, count_neighbors(&g, 4, 0));
}

// --- life_step ----------------------------------------------------------------

static void test_step_example(void) {
    TEST_HINT("calculer la génération suivante de la grille d'exemple", "les règles de survie et de naissance sont-elles toutes appliquées ?");
    const char *after[] = {
        "............", ".##....###..", ".##....#.#..", ".........#..", "............"
    };
    build(&g, EXAMPLE, 5);
    life_step(&g);
    assert_rows(&g, after, 5);
}

static void test_step_empty_stays_empty(void) {
    TEST_HINT("garder vide une grille vide", "une cellule morte sans voisine doit-elle naître ?");
    const char *rows[] = {".....", ".....", "....."};
    build(&g, rows, 3);
    life_step(&g);
    assert_rows(&g, rows, 3);
}

static void test_step_block_is_stable(void) {
    TEST_HINT("ne pas modifier un carré 2 × 2", "une cellule vivante qui a 3 voisines survit-elle ?");
    const char *rows[] = {"....", ".##.", ".##.", "...."};
    build(&g, rows, 4);
    life_step(&g);
    assert_rows(&g, rows, 4);
}

static void test_step_blinker_has_period_two(void) {
    TEST_HINT("faire osciller un clignotant", "modifiez-vous `g` pendant que vous le parcourez ?");
    const char *a[] = {".....", "..#..", "..#..", "..#..", "....."};
    const char *b[] = {".....", ".....", ".###.", ".....", "....."};
    build(&g, a, 5);
    life_step(&g);
    assert_rows(&g, b, 5);
    life_step(&g);
    assert_rows(&g, a, 5);
}

static void test_step_glider_moves_diagonally(void) {
    TEST_HINT("déplacer un planeur en diagonale", "toutes les cellules changent-elles bien en même temps ?");
    const char *rows[] = {
        "..#.......", "...#......", ".###......", "..........", "..........",
        "..........", "..........", "..........", "..........", ".........."
    };
    build(&g, rows, 10);
    build(&before, rows, 10);
    for (int i = 0; i < 4; i++) {
        life_step(&g);
    }
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            TEST_PLACE(x + 1, y + 1);
            TEST_ASSERT_EQUAL_INT(grid_get(&before, x, y), grid_get(&g, x + 1, y + 1));
        }
    }
}

static void test_step_works_across_edges(void) {
    TEST_HINT("faire traverser les bords à un motif", "votre calcul lit-il les voisines avec le comptage qui gère les bords ?");
    const char *a[] = {".....", ".....", "##..#", ".....", "....."};
    const char *b[] = {".....", "#....", "#....", "#....", "....."};
    build(&g, a, 5);
    life_step(&g);
    assert_rows(&g, b, 5);
}

// --- count_alive --------------------------------------------------------------

static void test_alive_example(void) {
    TEST_HINT("compter les cellules vivantes à partir de la cellule 0", "quel doit être le résultat quand `i` vaut `g->w * g->h` ?");
    build(&g, EXAMPLE, 5);
    TEST_ASSERT_EQUAL_INT(9, count_alive(&g, 0));
}

static void test_alive_starts_at_index(void) {
    TEST_HINT("compter seulement à partir de la cellule `i`", "comment retrouvez-vous `x` et `y` à partir de `i` ?");
    build(&g, EXAMPLE, 5);
    TEST_ASSERT_EQUAL_INT(9, count_alive(&g, 13));
    TEST_ASSERT_EQUAL_INT(8, count_alive(&g, 14));
    TEST_ASSERT_EQUAL_INT(0, count_alive(&g, 12 * 5));
}

static void test_alive_large_grid(void) {
    TEST_HINT("compter les 3 200 cellules d'une grille 80 × 40", "chaque appel récursif se rapproche-t-il du cas de base ?");
    grid_init(&g, 80, 40);
    for (int y = 0; y < 40; y++) {
        for (int x = 0; x < 80; x++) {
            grid_set(&g, x, y, 1);
        }
    }
    TEST_ASSERT_EQUAL_INT(3200, count_alive(&g, 0));
}

// --- colony_size --------------------------------------------------------------

static void test_colony_example(void) {
    TEST_HINT("mesurer les colonies de la grille d'exemple", "que doit retourner la fonction pour une cellule morte ou déjà visitée ?");
    build(&g, EXAMPLE, 5);
    grid_init(&visited, 12, 5);
    TEST_ASSERT_EQUAL_INT(4, colony_size(&g, &visited, 1, 1));
    TEST_ASSERT_EQUAL_INT(0, colony_size(&g, &visited, 2, 2));
    TEST_ASSERT_EQUAL_INT(5, colony_size(&g, &visited, 8, 1));
    TEST_ASSERT_EQUAL_INT(0, colony_size(&g, &visited, 5, 0));
}

static void test_colony_marks_only_its_cells(void) {
    TEST_HINT("marquer les cellules visitées sans modifier `g`", "dans quelle grille écrivez-vous la marque ?");
    build(&g, EXAMPLE, 5);
    build(&before, EXAMPLE, 5);
    grid_init(&visited, 12, 5);
    colony_size(&g, &visited, 1, 1);
    TEST_ASSERT_EQUAL_INT(1, grid_get(&visited, 2, 2));
    TEST_ASSERT_EQUAL_INT(0, grid_get(&visited, 8, 1));
    TEST_ASSERT_EQUAL_INT(0, memcmp(&g, &before, sizeof(t_grid)));
}

static void test_colony_includes_diagonals(void) {
    TEST_HINT("suivre les cellules qui se touchent en diagonale", "sur quelles voisines relancez-vous la fonction ?");
    const char *rows[] = {"......", ".##...", "..#...", "...#..", "......"};
    build(&g, rows, 5);
    grid_init(&visited, 6, 5);
    TEST_ASSERT_EQUAL_INT(4, colony_size(&g, &visited, 1, 1));
}

static void test_colony_crosses_edges(void) {
    TEST_HINT("suivre une colonie à travers un bord", "lisez-vous les cases avec les fonctions qui gèrent les bords ?");
    const char *rows[] = {".....", ".....", "#...#", ".....", "....."};
    build(&g, rows, 5);
    grid_init(&visited, 5, 5);
    TEST_ASSERT_EQUAL_INT(2, colony_size(&g, &visited, 0, 2));
}

static void test_colony_large_grid(void) {
    TEST_HINT("mesurer une colonie de 3 200 cellules", "à quel moment marquez-vous la cellule : avant ou après les appels récursifs ?");
    grid_init(&g, 80, 40);
    grid_init(&visited, 80, 40);
    for (int y = 0; y < 40; y++) {
        for (int x = 0; x < 80; x++) {
            grid_set(&g, x, y, 1);
        }
    }
    TEST_ASSERT_EQUAL_INT(3200, colony_size(&g, &visited, 10, 10));
}

// --- Contrôles du code source --------------------------------------------------

static void test_source_count_alive_sans_boucle(void) {
    TEST_HINT("ne contenir aucune boucle", "`count_alive` doit répéter son travail uniquement par des appels récursifs.");
    TEST_ASSERT_NO_LOOP("src/life.c", "count_alive");
}

static void test_source_count_alive_recursive(void) {
    TEST_HINT("s'appeler elle-même", "`count_alive` doit être récursive.");
    TEST_ASSERT_RECURSIVE("src/life.c", "count_alive");
}

static void test_source_colony_size_recursive(void) {
    TEST_HINT("s'appeler elle-même", "`colony_size` doit être récursive.");
    TEST_ASSERT_RECURSIVE("src/life.c", "colony_size");
}

int main(void) {
    UNITY_BEGIN();
    UNITY_GROUP("count_neighbors");
    RUN_TEST(test_neighbors_example);
    RUN_TEST(test_neighbors_ignores_the_cell_itself);
    RUN_TEST(test_neighbors_all_alive);
    RUN_TEST(test_neighbors_wraps_around_edges);
    UNITY_GROUP("life_step");
    RUN_TEST(test_step_example);
    RUN_TEST(test_step_empty_stays_empty);
    RUN_TEST(test_step_block_is_stable);
    RUN_TEST(test_step_blinker_has_period_two);
    RUN_TEST(test_step_glider_moves_diagonally);
    RUN_TEST(test_step_works_across_edges);
    UNITY_GROUP("count_alive");
    RUN_TEST(test_alive_example);
    RUN_TEST(test_alive_starts_at_index);
    RUN_TEST(test_alive_large_grid);
    RUN_TEST(test_source_count_alive_sans_boucle);
    RUN_TEST(test_source_count_alive_recursive);
    UNITY_GROUP("colony_size");
    RUN_TEST(test_colony_example);
    RUN_TEST(test_colony_marks_only_its_cells);
    RUN_TEST(test_colony_includes_diagonals);
    RUN_TEST(test_colony_crosses_edges);
    RUN_TEST(test_colony_large_grid);
    RUN_TEST(test_source_colony_size_recursive);
    return UNITY_END();
}
