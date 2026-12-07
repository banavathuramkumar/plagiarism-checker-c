#include "lcs.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int is_word_char(unsigned char c) {
    return isalnum(c) || c == '_';
}

char *read_entire_file(const char *path, size_t *out_len) {
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        return NULL;
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NULL;
    }

    long size = ftell(fp);
    if (size < 0) {
        fclose(fp);
        return NULL;
    }
    rewind(fp);

    char *buf = (char *)malloc((size_t)size + 1);
    if (!buf) {
        fclose(fp);
        return NULL;
    }

    size_t read_bytes = fread(buf, 1, (size_t)size, fp);
    buf[read_bytes] = '\0';
    fclose(fp);

    if (out_len) {
        *out_len = read_bytes;
    }
    return buf;
}

static int append_token(TokenList *list, const char *start, size_t len) {
    if (list->count == list->capacity) {
        size_t new_cap = list->capacity == 0 ? 64 : list->capacity * 2;
        WordToken *new_items = (WordToken *)realloc(list->items, new_cap * sizeof(WordToken));
        if (!new_items) {
            return -1;
        }
        list->items = new_items;
        list->capacity = new_cap;
    }

    char *orig = (char *)malloc(len + 1);
    char *lower = (char *)malloc(len + 1);
    if (!orig || !lower) {
        free(orig);
        free(lower);
        return -1;
    }

    for (size_t i = 0; i < len; i++) {
        orig[i] = start[i];
        lower[i] = (char)tolower((unsigned char)start[i]);
    }
    orig[len] = '\0';
    lower[len] = '\0';

    list->items[list->count].original = orig;
    list->items[list->count].word = lower;
    list->count++;
    return 0;
}

int tokenize_words(const char *text, TokenList *out_list) {
    out_list->items = NULL;
    out_list->count = 0;
    out_list->capacity = 0;

    if (!text) {
        return 0;
    }

    const char *p = text;
    while (*p != '\0') {
        while (*p != '\0' && !is_word_char((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        const char *start = p;
        while (*p != '\0' && is_word_char((unsigned char)*p)) {
            p++;
        }
        if (append_token(out_list, start, (size_t)(p - start)) != 0) {
            free_token_list(out_list);
            return -1;
        }
    }
    return 0;
}

void free_token_list(TokenList *list) {
    if (!list) {
        return;
    }
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i].word);
        free(list->items[i].original);
    }
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

int compute_lcs(const TokenList *t1, const TokenList *t2, LcsResult *out_res) {
    memset(out_res, 0, sizeof(*out_res));
    size_t m = t1->count;
    size_t n = t2->count;

    out_res->words1_count = m;
    out_res->words2_count = n;

    if (m > 0) {
        out_res->matched1 = (int *)calloc(m, sizeof(int));
        if (!out_res->matched1) {
            return -1;
        }
    }
    if (n > 0) {
        out_res->matched2 = (int *)calloc(n, sizeof(int));
        if (!out_res->matched2) {
            free(out_res->matched1);
            out_res->matched1 = NULL;
            return -1;
        }
    }

    if (m == 0 || n == 0) {
        out_res->lcs_length = 0;
        out_res->percentage = 0;
        return 0;
    }

    size_t cols = n + 1;
    size_t *dp = (size_t *)calloc((m + 1) * cols, sizeof(size_t));
    if (!dp) {
        free_lcs_result(out_res);
        return -1;
    }

    for (size_t i = 1; i <= m; i++) {
        for (size_t j = 1; j <= n; j++) {
            if (strcmp(t1->items[i - 1].word, t2->items[j - 1].word) == 0) {
                dp[i * cols + j] = dp[(i - 1) * cols + (j - 1)] + 1;
            } else {
                size_t up = dp[(i - 1) * cols + j];
                size_t left = dp[i * cols + (j - 1)];
                dp[i * cols + j] = up > left ? up : left;
            }
        }
    }

    out_res->lcs_length = dp[m * cols + n];

    /* Backtrack to mark matched word positions in both documents */
    size_t i = m;
    size_t j = n;
    while (i > 0 && j > 0) {
        if (strcmp(t1->items[i - 1].word, t2->items[j - 1].word) == 0) {
            out_res->matched1[i - 1] = 1;
            out_res->matched2[j - 1] = 1;
            i--;
            j--;
        } else if (dp[(i - 1) * cols + j] > dp[i * cols + (j - 1)]) {
            i--;
        } else {
            j--;
        }
    }

    free(dp);

    double total_words = (double)(m + n);
    double score = (2.0 * (double)out_res->lcs_length) / total_words;
    out_res->percentage = (int)llround(score * 100.0);

    return 0;
}

void free_lcs_result(LcsResult *res) {
    if (!res) {
        return;
    }
    free(res->matched1);
    free(res->matched2);
    res->matched1 = NULL;
    res->matched2 = NULL;
}

const char *similarity_level(int percentage) {
    if (percentage <= 40) {
        return "Low similarity";
    } else if (percentage <= 70) {
        return "Moderate similarity";
    }
    return "High similarity (Possible plagiarism)";
}
