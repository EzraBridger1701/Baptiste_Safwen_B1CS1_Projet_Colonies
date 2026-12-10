#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unity.h"
#include "grid.h"
#include "ranking.h"

// Les listes des tests restent accessibles ici : un test interrompu ne provoque
// donc pas de fuite mémoire en plus de son échec.
static t_ranking r, other;
static t_grid g, before;

static void build(t_grid *t, const char *rows[], int h) {
    grid_init(t, (int) strlen(rows[0]), h);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < t->w; x++) {
            t->cells[y][x] = rows[y][x] == '#';
        }
    }
}

static const char *EXAMPLE[] = {
    "............", ".##.....#...", ".##....###..", ".........#..", "............"
};

// Cellule créée par le test, indépendamment de create_colony.
static t_colony *make(int size, int x, int y) {
    t_colony *c = malloc(sizeof(t_colony));
    c->size = size;
    c->x = x;
    c->y = y;
    c->next = NULL;
    return c;
}

// Libération par le test, indépendamment de free_ranking.
static void drop(t_ranking *t) {
    while (t->head != NULL) {
        t_colony *next = t->head->next;
        free(t->head);
        t->head = next;
    }
}

// Construit une liste dans l'ordre donné, sans passer par insert_sorted.
static void chain(t_ranking *t, const int sizes[], int n) {
    t->head = NULL;
    for (int i = n - 1; i >= 0; i--) {
        t_colony *c = make(sizes[i], i, 0);
        c->next = t->head;
        t->head = c;
    }
}

// Vérifie les tailles, puis les abscisses (qui identifient chaque colonie).
static void assert_list(const t_ranking *t, const int sizes[], const int xs[], int n) {
    const t_colony *cur = t->head;
    for (int i = 0; i < n; i++) {
        TEST_ASSERT_NOT_NULL(cur);
        TEST_ASSERT_EQUAL_INT(sizes[i], cur->size);
        if (xs != NULL) {
            TEST_ASSERT_EQUAL_INT(xs[i], cur->x);
        }
        cur = cur->next;
    }
    TEST_ASSERT_NULL(cur);
}

// Exécute print_ranking dans un fichier et range ce qui a été écrit dans text.
static void capture(const t_ranking *t, int n, char *text, int capacity) {
    FILE *f = tmpfile();
    const char *name = NULL;
    if (f == NULL) {
        name = "test-print.tmp";
        f = fopen(name, "w+");
    }
    TEST_ASSERT_NOT_NULL(f);
    print_ranking(f, t, n);
    rewind(f);
    size_t length = fread(text, 1, (size_t) capacity - 1, f);
    text[length] = '\0';
    fclose(f);
    if (name != NULL) {
        remove(name);
    }
}

// --- create_colony -------------------------------------------------------------

static void test_create_fields(void) {
    TEST_HINT("créer une colonie avec sa taille et sa position", "chaque champ reçoit-il le bon paramètre ?");
    t_colony *c = create_colony(5, 8, 1);
    TEST_ASSERT_NOT_NULL(c);
    r.head = c;
    TEST_ASSERT_EQUAL_INT(5, c->size);
    TEST_ASSERT_EQUAL_INT(8, c->x);
    TEST_ASSERT_EQUAL_INT(1, c->y);
    TEST_ASSERT_NULL(c->next);
    drop(&r);
}

static void test_create_distinct(void) {
    TEST_HINT("créer deux colonies distinctes", "la colonie est-elle allouée avec `malloc` ?");
    t_colony *a = create_colony(1, 0, 0);
    TEST_ASSERT_NOT_NULL(a);
    r.head = a;
    t_colony *b = create_colony(2, 3, 4);
    TEST_ASSERT_NOT_NULL(b);
    a->next = b;
    TEST_ASSERT_TRUE(a != b);
    TEST_ASSERT_EQUAL_INT(1, a->size);
    TEST_ASSERT_EQUAL_INT(2, b->size);
    drop(&r);
}

// --- insert_sorted ---------------------------------------------------------------

static void test_insert_into_empty(void) {
    TEST_HINT("insérer dans un classement vide", "que vaut `r->head` au départ ?");
    r.head = NULL;
    insert_sorted(&r, make(4, 1, 1));
    int sizes[] = {4};
    assert_list(&r, sizes, NULL, 1);
    drop(&r);
}

static void test_insert_at_head(void) {
    TEST_HINT("insérer une colonie plus grande que toutes les autres", "dans ce cas, quel pointeur doit changer ?");
    int start[] = {5, 3};
    chain(&r, start, 2);
    insert_sorted(&r, make(9, 7, 0));
    int sizes[] = {9, 5, 3};
    assert_list(&r, sizes, NULL, 3);
    drop(&r);
}

static void test_insert_at_tail(void) {
    TEST_HINT("insérer une colonie plus petite que toutes les autres", "votre parcours s'arrête-t-il avant de sortir de la liste ?");
    int start[] = {5, 3};
    chain(&r, start, 2);
    insert_sorted(&r, make(1, 7, 0));
    int sizes[] = {5, 3, 1};
    assert_list(&r, sizes, NULL, 3);
    drop(&r);
}

static void test_insert_in_middle(void) {
    TEST_HINT("insérer une colonie au milieu du classement", "après quelle colonie faut-il la raccrocher ?");
    int start[] = {9, 5, 1};
    chain(&r, start, 3);
    insert_sorted(&r, make(3, 7, 0));
    int sizes[] = {9, 5, 3, 1};
    assert_list(&r, sizes, NULL, 4);
    drop(&r);
}

static void test_insert_after_equal_sizes(void) {
    TEST_HINT("placer une colonie après celles de même taille", "comparez-vous avec `>` ou avec `>=` ?");
    r.head = NULL;
    int order[] = {3, 7, 5, 7, 3, 9};
    for (int i = 0; i < 6; i++) {
        insert_sorted(&r, make(order[i], i, 0));
    }
    int sizes[] = {9, 7, 7, 5, 3, 3};
    int xs[] = {5, 1, 3, 2, 0, 4};
    assert_list(&r, sizes, xs, 6);
    drop(&r);
}

// --- ranking_length -------------------------------------------------------------

static void test_length_empty(void) {
    TEST_HINT("compter les colonies d'un classement vide", "que doit retourner le cas de base ?");
    TEST_ASSERT_EQUAL_INT(0, ranking_length(NULL));
}

static void test_length_example(void) {
    TEST_HINT("compter les colonies d'un classement", "chaque appel ajoute-t-il 1 avant de passer à la suite ?");
    int start[] = {9, 5, 3};
    chain(&r, start, 3);
    TEST_ASSERT_EQUAL_INT(3, ranking_length(r.head));
    TEST_ASSERT_EQUAL_INT(2, ranking_length(r.head->next));
    drop(&r);
}

static void test_length_long_list(void) {
    TEST_HINT("compter 1 000 colonies", "chaque appel récursif se rapproche-t-il du cas de base ?");
    int sizes[1000];
    for (int i = 0; i < 1000; i++) {
        sizes[i] = 1000 - i;
    }
    chain(&r, sizes, 1000);
    TEST_ASSERT_EQUAL_INT(1000, ranking_length(r.head));
    drop(&r);
}

static void test_source_length_sans_boucle(void) {
    TEST_HINT("ne contenir aucune boucle", "`ranking_length` doit avancer dans la liste uniquement par des appels récursifs.");
    TEST_ASSERT_NO_LOOP("src/ranking.c", "ranking_length");
}

static void test_source_length_recursive(void) {
    TEST_HINT("s'appeler elle-même", "`ranking_length` doit être récursive.");
    TEST_ASSERT_RECURSIVE("src/ranking.c", "ranking_length");
}

// --- print_ranking --------------------------------------------------------------

static void test_print_format(void) {
    TEST_HINT("écrire le classement au format attendu", "comparez votre ligne avec « 1. taille 5, en (8, 1) », espaces compris ; écrivez-vous bien dans `out` ?");
    r.head = make(5, 8, 1);
    r.head->next = make(4, 1, 1);
    char text[256];
    capture(&r, 2, text, sizeof text);
    TEST_ASSERT_EQUAL_STRING("1. taille 5, en (8, 1)\n2. taille 4, en (1, 1)\n", text);
    drop(&r);
}

static void test_print_only_first(void) {
    TEST_HINT("n'écrire que les n premières colonies", "votre parcours s'arrête-t-il après n lignes ?");
    int start[] = {9, 5, 3};
    chain(&r, start, 3);
    char text[256];
    capture(&r, 2, text, sizeof text);
    TEST_ASSERT_EQUAL_STRING("1. taille 9, en (0, 0)\n2. taille 5, en (1, 0)\n", text);
    capture(&r, 0, text, sizeof text);
    TEST_ASSERT_EQUAL_STRING("", text);
    drop(&r);
}

static void test_print_fewer_than_n(void) {
    TEST_HINT("écrire tout le classement quand il contient moins de n colonies", "votre parcours s'arrête-t-il à la fin de la liste ?");
    r.head = make(4, 1, 1);
    char text[256];
    capture(&r, 10, text, sizeof text);
    TEST_ASSERT_EQUAL_STRING("1. taille 4, en (1, 1)\n", text);
    drop(&r);
    capture(&r, 10, text, sizeof text);
    TEST_ASSERT_EQUAL_STRING("", text);
}

// --- free_ranking ----------------------------------------------------------------

static void test_free_empties(void) {
    TEST_HINT("libérer le classement et le laisser vide", "remettez-vous `r->head` à `NULL` à la fin ?");
    int start[] = {9, 5, 3};
    chain(&r, start, 3);
    free_ranking(&r);
    TEST_ASSERT_NULL(r.head);
}

static void test_free_empty_ranking(void) {
    TEST_HINT("libérer un classement déjà vide", "que se passe-t-il si `r->head` vaut `NULL` dès le départ ?");
    r.head = NULL;
    free_ranking(&r);
    TEST_ASSERT_NULL(r.head);
}

// --- rank_colonies -----------------------------------------------------------------

static void test_rank_example(void) {
    TEST_HINT("classer les colonies de la grille d'exemple", "parcourez-vous toute la grille, en appelant `colony_size` sur chaque case ?");
    build(&g, EXAMPLE, 5);
    r = rank_colonies(&g);
    int sizes[] = {5, 4};
    int xs[] = {8, 1};
    assert_list(&r, sizes, xs, 2);
    TEST_ASSERT_EQUAL_INT(1, r.head->y);
    TEST_ASSERT_EQUAL_INT(1, r.head->next->y);
    drop(&r);
}

static void test_rank_empty_grid(void) {
    TEST_HINT("classer une grille sans cellule vivante", "créez-vous une colonie même quand `colony_size` retourne 0 ?");
    grid_init(&g, 8, 6);
    r = rank_colonies(&g);
    TEST_ASSERT_NULL(r.head);
}

static void test_rank_ties_in_scan_order(void) {
    TEST_HINT("classer des colonies de même taille dans l'ordre du parcours", "parcourez-vous la grille ligne par ligne, de haut en bas ?");
    const char *rows[] = {
        "#.....#.",
        "........",
        "..##....",
        "........",
        "...#....",
    };
    build(&g, rows, 5);
    r = rank_colonies(&g);
    int sizes[] = {2, 1, 1, 1};
    int xs[] = {2, 0, 6, 3};
    assert_list(&r, sizes, xs, 4);
    drop(&r);
}

static void test_rank_each_colony_once(void) {
    TEST_HINT("compter chaque colonie une seule fois", "utilisez-vous la même grille `visited`, initialisée une fois, pour tout le parcours ?");
    const char *rows[] = {
        "......",
        "###...",
        "###...",
        "......",
        "....#.",
        "....#.",
    };
    build(&g, rows, 6);
    r = rank_colonies(&g);
    int sizes[] = {6, 2};
    assert_list(&r, sizes, NULL, 2);
    drop(&r);
}

static void test_rank_keeps_grid(void) {
    TEST_HINT("classer les colonies sans modifier la grille", "marquez-vous les cellules dans `g` au lieu d'une grille `visited` ?");
    build(&g, EXAMPLE, 5);
    build(&before, EXAMPLE, 5);
    r = rank_colonies(&g);
    TEST_ASSERT_EQUAL_INT(0, memcmp(&g, &before, sizeof(t_grid)));
    drop(&r);
}

static void test_rank_twice(void) {
    TEST_HINT("classer la même grille deux fois de suite", "remettez-vous la grille `visited` à zéro à chaque appel ?");
    build(&g, EXAMPLE, 5);
    r = rank_colonies(&g);
    other = rank_colonies(&g);
    int sizes[] = {5, 4};
    assert_list(&other, sizes, NULL, 2);
    drop(&r);
    drop(&other);
}

static void test_rank_large_grid(void) {
    TEST_HINT("classer les 797 colonies d'une grille 80 × 40", "la grille `visited` a-t-elle les dimensions de `g` ?");
    grid_init(&g, 80, 40);
    for (int y = 0; y < 40; y += 2) {
        for (int x = 0; x < 80; x += 2) {
            grid_set(&g, x, y, 1);
        }
    }
    grid_set(&g, 41, 21, 1);
    r = rank_colonies(&g);
    TEST_ASSERT_EQUAL_INT(797, ranking_length(r.head));
    TEST_ASSERT_EQUAL_INT(5, r.head->size);
    TEST_ASSERT_EQUAL_INT(40, r.head->x);
    TEST_ASSERT_EQUAL_INT(20, r.head->y);
    drop(&r);
}

// --- remove_small ------------------------------------------------------------------

static void test_remove_nothing(void) {
    TEST_HINT("ne rien retirer quand toutes les colonies sont assez grandes", "retournez-vous bien le nombre de colonies retirées ?");
    int start[] = {9, 5, 3};
    chain(&r, start, 3);
    TEST_ASSERT_EQUAL_INT(0, remove_small(&r, 3));
    assert_list(&r, start, NULL, 3);
    drop(&r);
}

static void test_remove_at_end(void) {
    TEST_HINT("retirer les plus petites colonies", "le classement est trié : où se trouvent les colonies à retirer ?");
    int start[] = {9, 5, 3, 1, 1};
    chain(&r, start, 5);
    TEST_ASSERT_EQUAL_INT(3, remove_small(&r, 4));
    int sizes[] = {9, 5};
    assert_list(&r, sizes, NULL, 2);
    drop(&r);
}

static void test_remove_all(void) {
    TEST_HINT("retirer toutes les colonies", "que devient `r->head` quand la première colonie est retirée ?");
    int start[] = {3, 2, 1};
    chain(&r, start, 3);
    TEST_ASSERT_EQUAL_INT(3, remove_small(&r, 10));
    TEST_ASSERT_NULL(r.head);
}

static void test_remove_from_empty(void) {
    TEST_HINT("retirer dans un classement vide", "que se passe-t-il si `r->head` vaut `NULL` dès le départ ?");
    r.head = NULL;
    TEST_ASSERT_EQUAL_INT(0, remove_small(&r, 5));
    TEST_ASSERT_NULL(r.head);
}

int main(void) {
    UNITY_BEGIN();
    UNITY_GROUP("create_colony");
    RUN_TEST(test_create_fields);
    RUN_TEST(test_create_distinct);
    UNITY_GROUP("insert_sorted");
    RUN_TEST(test_insert_into_empty);
    RUN_TEST(test_insert_at_head);
    RUN_TEST(test_insert_at_tail);
    RUN_TEST(test_insert_in_middle);
    RUN_TEST(test_insert_after_equal_sizes);
    UNITY_GROUP("ranking_length");
    RUN_TEST(test_length_empty);
    RUN_TEST(test_length_example);
    RUN_TEST(test_length_long_list);
    RUN_TEST(test_source_length_sans_boucle);
    RUN_TEST(test_source_length_recursive);
    UNITY_GROUP("print_ranking");
    RUN_TEST(test_print_format);
    RUN_TEST(test_print_only_first);
    RUN_TEST(test_print_fewer_than_n);
    UNITY_GROUP("free_ranking");
    RUN_TEST(test_free_empties);
    RUN_TEST(test_free_empty_ranking);
    UNITY_GROUP("rank_colonies");
    RUN_TEST(test_rank_example);
    RUN_TEST(test_rank_empty_grid);
    RUN_TEST(test_rank_ties_in_scan_order);
    RUN_TEST(test_rank_each_colony_once);
    RUN_TEST(test_rank_keeps_grid);
    RUN_TEST(test_rank_twice);
    RUN_TEST(test_rank_large_grid);
    UNITY_GROUP("remove_small");
    RUN_TEST(test_remove_nothing);
    RUN_TEST(test_remove_at_end);
    RUN_TEST(test_remove_all);
    RUN_TEST(test_remove_from_empty);
    return UNITY_END();
}
