/* Unity Test Framework - Implementation */

#include "unity.h"

UnityState Unity;

// --- Rapport (output/rapport.md) -----------------------------------------------
// Écrit seulement si test-local.sh définit COLONIES_REPORT. Le fichier est réécrit à chaque
// test : si le programme plante, il indique le test en cours.

#define MAX_GROUPS 32
#define DETAIL_SIZE 160

typedef struct {
    const char *name;
    int failed;
    const char *check;
    const char *hint;
    char detail[DETAIL_SIZE];
} Group;

static Group groups[MAX_GROUPS];
static int group_count = 0;
static const char *current_test = NULL, *current_check = NULL, *current_hint = NULL;
static int place_set = 0, place_x, place_y;

static Group *current_group(void) {
    if (group_count == 0) {
        Unity_Group("tests");
    }
    return &groups[group_count - 1];
}

static void write_report(void) {
    const char *path = getenv("COLONIES_REPORT");
    const char *part = getenv("COLONIES_PART");
    if (path == NULL) {
        return;
    }
    FILE *report = fopen(path, "w");
    if (report == NULL) {
        return;
    }
    fprintf(report, "# Partie %s : ", part ? part : "?");
    if (current_test != NULL) {
        fprintf(report, "arrêt du programme\n\n");
        fprintf(report, "Le programme s'est arrêté dans **`%s`** (plantage ou récursion sans fin), pendant le test `%s`.\n",
                current_group()->name, current_test);
        if (current_hint != NULL) {
            fprintf(report, "\nPiste : %s\n", current_hint);
        }
    } else {
        fprintf(report, "%d/%d\n", Unity.tests_passed, Unity.tests_run);
    }
    int number = 0;
    for (int i = 0; i < group_count; i++) {
        if (groups[i].failed == 0) {
            continue;
        }
        if (number == 0) {
            fputs("\nÀ corriger, dans cet ordre :\n\n", report);
        }
        number++;
        fprintf(report, "%d. **`%s`** (%d échec%s) : %s.", number, groups[i].name, groups[i].failed,
                groups[i].failed > 1 ? "s" : "", groups[i].check ? groups[i].check : "test en échec");
        fprintf(report, "%s%s  \n", groups[i].detail[0] ? " " : "", groups[i].detail);
        if (groups[i].hint != NULL) {
            fprintf(report, "   Piste : %s\n", groups[i].hint);
        }
    }
    fclose(report);
}

// Seul le premier échec de chaque fonction est détaillé : les suivants ont souvent la même cause.
static void record_failure(const char *detail) {
    Group *group = current_group();
    group->failed++;
    if (group->failed == 1) {
        group->check = current_check;
        group->hint = current_hint;
        snprintf(group->detail, DETAIL_SIZE, "%s", detail);
    }
}

void Unity_Group(const char *name) {
    if (group_count < MAX_GROUPS) {
        groups[group_count].name = name;
        group_count++;
    }
}

void Unity_Hint(const char *check, const char *hint) {
    current_check = check;
    current_hint = hint;
    write_report();
}

void Unity_Place(int x, int y) {
    place_set = 1;
    place_x = x;
    place_y = y;
}

// --- Contrôles du code source ----------------------------------------------------

// Lit un fichier source, sans ses commentaires ni le contenu de ses chaînes.
static char *read_clean_source(const char *path) {
    char parent[256];
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        snprintf(parent, sizeof parent, "../%s", path);  // lancé depuis le dossier de build de CLion
        file = fopen(parent, "rb");
    }
    if (file == NULL) {
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char *code = malloc((size_t) size + 1);
    if (code == NULL) {
        fclose(file);
        return NULL;
    }
    size_t length = fread(code, 1, (size_t) size, file);
    fclose(file);
    code[length] = '\0';

    size_t out = 0;
    for (size_t i = 0; i < length; i++) {
        if (code[i] == '/' && code[i + 1] == '/') {
            while (i < length && code[i] != '\n') i++;
            code[out++] = '\n';
        } else if (code[i] == '/' && code[i + 1] == '*') {
            i += 2;
            while (i < length && !(code[i] == '*' && code[i + 1] == '/')) i++;
            i++;
            code[out++] = ' ';
        } else if (code[i] == '"' || code[i] == '\'') {
            char quote = code[i++];
            while (i < length && code[i] != quote) {
                if (code[i] == '\\') i++;
                i++;
            }
            code[out++] = ' ';
        } else {
            code[out++] = code[i];
        }
    }
    code[out] = '\0';
    return code;
}

static int is_identifier_char(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

// Prochaine occurrence du mot word dans [from, end[, ou NULL.
static const char *find_word(const char *from, const char *end, const char *word, const char *start) {
    size_t size = strlen(word);
    for (const char *p = from; p + size <= end; p++) {
        if (strncmp(p, word, size) == 0 && (p == start || !is_identifier_char(p[-1])) &&
            !is_identifier_char(p[size])) {
            return p;
        }
    }
    return NULL;
}

static const char *skip_spaces(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
    return p;
}

// Situe le corps { ... } de la définition de function. Retourne 1 si elle est trouvée.
static int find_body(const char *code, const char *function, const char **body, const char **end) {
    const char *stop = code + strlen(code);
    for (const char *p = find_word(code, stop, function, code); p != NULL;
         p = find_word(p + 1, stop, function, code)) {
        const char *q = skip_spaces(p + strlen(function));
        if (*q != '(') continue;
        int depth = 0;
        do {
            depth += (*q == '(') - (*q == ')');
            q++;
        } while (*q != '\0' && depth > 0);
        q = skip_spaces(q);
        if (*q != '{') continue;
        const char *start = ++q;
        depth = 1;
        while (*q != '\0' && depth > 0) {
            depth += (*q == '{') - (*q == '}');
            q++;
        }
        *body = start;
        *end = q;
        return 1;
    }
    return 0;
}

static void assert_source(int line, const char *path, const char *function, int want_recursive) {
    const char *body, *end;
    char *code = read_clean_source(path);
    int found = code != NULL && find_body(code, function, &body, &end);
    int ok = 0;
    if (found && want_recursive) {
        const char *p = find_word(body, end, function, body);
        while (p != NULL && *skip_spaces(p + strlen(function)) != '(') {
            p = find_word(p + 1, end, function, body);
        }
        ok = p != NULL;
    } else if (found) {
        ok = find_word(body, end, "for", body) == NULL && find_word(body, end, "while", body) == NULL &&
             find_word(body, end, "do", body) == NULL && find_word(body, end, "goto", body) == NULL;
    }
    free(code);
    if (!ok) {
        Unity_Fail(line, found ? "Controle du code source" : "Fonction introuvable dans le fichier source");
    }
}

void Unity_AssertNoLoop(int line, const char *path, const char *function) {
    assert_source(line, path, function, 0);
}

void Unity_AssertRecursive(int line, const char *path, const char *function) {
    assert_source(line, path, function, 1);
}

// ------------------------------------------------------------------------------

void Unity_Begin(void) {
    Unity.tests_run = 0;
    Unity.tests_passed = 0;
    Unity.tests_failed = 0;
    Unity.abort_enabled = 0;
    
    printf("\n");
    printf("========================================\n");
    printf("   UNITY TEST FRAMEWORK\n");
    printf("========================================\n\n");
}

int Unity_End(void) {
    printf("\n");
    printf("========================================\n");
    printf("   TEST SUMMARY\n");
    printf("========================================\n");
    printf("Tests Run:    %d\n", Unity.tests_run);
    printf("%sPassed:%s       %d\n", UNITY_COLOR_GREEN, UNITY_COLOR_RESET, Unity.tests_passed);
    printf("%sFailed:%s       %d\n", UNITY_COLOR_RED, UNITY_COLOR_RESET, Unity.tests_failed);
    printf("========================================\n\n");
    
    if (Unity.tests_failed == 0) {
        printf("%s✓ ALL TESTS PASSED!%s\n\n", UNITY_COLOR_GREEN, UNITY_COLOR_RESET);
        return 0;
    } else {
        printf("%s✗ SOME TESTS FAILED%s\n\n", UNITY_COLOR_RED, UNITY_COLOR_RESET);
        return 1;
    }
}

void Unity_RunTest(void (*func)(void), const char* name) {
    Unity.tests_run++;
    current_test = name;
    current_check = current_hint = NULL;
    place_set = 0;
    write_report();

    printf("Running: %s ... ", name);
    fflush(stdout);
    
    // Simple exception handling with setjmp/longjmp
    if (setjmp(Unity.abort_frame) == 0) {
        Unity.abort_enabled = 1;
        func();
        Unity.abort_enabled = 0;
        
        Unity.tests_passed++;
        printf("%s✓ PASS%s\n", UNITY_COLOR_GREEN, UNITY_COLOR_RESET);
    } else {
        // Test failed (longjmp was called)
        Unity.abort_enabled = 0;
        Unity.tests_failed++;
        // Error message already printed by Unity_Fail*
    }
    current_test = NULL;
    write_report();
}

void Unity_Fail(int line, const char* msg) {
    printf("\n");
    printf("%s✗ FAIL%s\n", UNITY_COLOR_RED, UNITY_COLOR_RESET);
    printf("  Line %d: %s\n", line, msg);
    record_failure("");

    if (Unity.abort_enabled) {
        longjmp(Unity.abort_frame, 1);
    }
}

void Unity_FailInt(int line, int expected, int actual) {
    printf("\n");
    printf("%s✗ FAIL%s\n", UNITY_COLOR_RED, UNITY_COLOR_RESET);
    printf("  Line %d: Expected %d but was %d\n", line, expected, actual);
    char detail[DETAIL_SIZE];
    if (place_set) {
        snprintf(detail, sizeof detail, "Case (%d, %d) : attendu `%d`, obtenu `%d`.", place_x, place_y, expected, actual);
    } else {
        snprintf(detail, sizeof detail, "Attendu `%d`, obtenu `%d`.", expected, actual);
    }
    record_failure(detail);

    if (Unity.abort_enabled) {
        longjmp(Unity.abort_frame, 1);
    }
}

void Unity_FailString(int line, const char* expected, const char* actual) {
    printf("\n");
    printf("%s✗ FAIL%s\n", UNITY_COLOR_RED, UNITY_COLOR_RESET);
    printf("  Line %d:\n", line);
    printf("    Expected: \"%s\"\n", expected);
    printf("    Actual:   \"%s\"\n", actual);
    record_failure("");

    if (Unity.abort_enabled) {
        longjmp(Unity.abort_frame, 1);
    }
}

void Unity_FailPtr(int line, const void* expected, const void* actual) {
    printf("\n");
    printf("%s✗ FAIL%s\n", UNITY_COLOR_RED, UNITY_COLOR_RESET);
    printf("  Line %d:\n", line);
    printf("    Expected: %p\n", expected);
    printf("    Actual:   %p\n", actual);
    record_failure("");

    if (Unity.abort_enabled) {
        longjmp(Unity.abort_frame, 1);
    }
}
