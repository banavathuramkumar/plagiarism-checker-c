#include "lcs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_report(const TokenList *t1, const TokenList *t2, const LcsResult *res, int show_matches) {
    printf("\n========================================\n");
    printf("       PLAGIARISM CHECKER (LCS - C)     \n");
    printf("========================================\n");
    printf("Document 1 Words : %zu\n", res->words1_count);
    printf("Document 2 Words : %zu\n", res->words2_count);
    printf("LCS Match Length : %zu words\n", res->lcs_length);
    printf("Similarity Score : %d%%\n", res->percentage);
    printf("Assessment       : %s\n", similarity_level(res->percentage));
    printf("========================================\n");

    if (show_matches && res->lcs_length > 0) {
        printf("\nMatched LCS Words (%zu):\n", res->lcs_length);
        for (size_t i = 0; i < t1->count; i++) {
            if (res->matched1[i]) {
                printf("%s ", t1->items[i].original);
            }
        }
        printf("\n");

        printf("\nDocument 1 ([word] = matched):\n");
        for (size_t i = 0; i < t1->count; i++) {
            if (res->matched1[i]) {
                printf("[%s] ", t1->items[i].original);
            } else {
                printf("%s ", t1->items[i].original);
            }
        }
        printf("\n");

        printf("\nDocument 2 ([word] = matched):\n");
        for (size_t j = 0; j < t2->count; j++) {
            if (res->matched2[j]) {
                printf("[%s] ", t2->items[j].original);
            } else {
                printf("%s ", t2->items[j].original);
            }
        }
        printf("\n");
    }
}

static int compare_texts(const char *text1, const char *text2, int show_matches) {
    TokenList t1, t2;
    if (tokenize_words(text1, &t1) != 0 || tokenize_words(text2, &t2) != 0) {
        fprintf(stderr, "Error: Out of memory during tokenization.\n");
        free_token_list(&t1);
        free_token_list(&t2);
        return 1;
    }

    LcsResult res;
    if (compute_lcs(&t1, &t2, &res) != 0) {
        fprintf(stderr, "Error: Out of memory computing LCS.\n");
        free_token_list(&t1);
        free_token_list(&t2);
        return 1;
    }

    print_report(&t1, &t2, &res, show_matches);

    free_lcs_result(&res);
    free_token_list(&t1);
    free_token_list(&t2);
    return 0;
}

static int compare_files(const char *path1, const char *path2, int show_matches) {
    char *text1 = read_entire_file(path1, NULL);
    if (!text1) {
        fprintf(stderr, "Error: Could not open file '%s'\n", path1);
        return 1;
    }

    char *text2 = read_entire_file(path2, NULL);
    if (!text2) {
        fprintf(stderr, "Error: Could not open file '%s'\n", path2);
        free(text1);
        return 1;
    }

    int rc = compare_texts(text1, text2, show_matches);
    free(text1);
    free(text2);
    return rc;
}

static void strip_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

static int run_interactive(void) {
    int choice = 0;
    char path1[512];
    char path2[512];
    char buf1[4096];
    char buf2[4096];

    while (1) {
        printf("\n--- Plagiarism Checker (C / LCS) ---\n");
        printf("1. Compare two text files\n");
        printf("2. Compare two inline text snippets\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Invalid input.\n");
            continue;
        }
        getchar(); /* consume trailing newline */

        if (choice == 1) {
            printf("Enter path to Document 1: ");
            if (!fgets(path1, sizeof(path1), stdin)) break;
            strip_newline(path1);

            printf("Enter path to Document 2: ");
            if (!fgets(path2, sizeof(path2), stdin)) break;
            strip_newline(path2);

            compare_files(path1, path2, 1);
        } else if (choice == 2) {
            printf("Enter Document 1 text (single line): ");
            if (!fgets(buf1, sizeof(buf1), stdin)) break;
            strip_newline(buf1);

            printf("Enter Document 2 text (single line): ");
            if (!fgets(buf2, sizeof(buf2), stdin)) break;
            strip_newline(buf2);

            compare_texts(buf1, buf2, 1);
        } else if (choice == 3) {
            printf("Goodbye!\n");
            return 0;
        } else {
            printf("Invalid choice. Please select 1-3.\n");
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc == 1) {
        return run_interactive();
    }

    int show_matches = 0;
    const char *file1 = NULL;
    const char *file2 = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--show-matches") == 0 || strcmp(argv[i], "-m") == 0) {
            show_matches = 1;
        } else if (!file1) {
            file1 = argv[i];
        } else if (!file2) {
            file2 = argv[i];
        } else {
            fprintf(stderr, "Usage: %s [--show-matches|-m] <file1> <file2>\n", argv[0]);
            return 1;
        }
    }

    if (!file1 || !file2) {
        fprintf(stderr, "Usage: %s [--show-matches|-m] <file1> <file2>\n", argv[0]);
        return 1;
    }

    return compare_files(file1, file2, show_matches);
}
