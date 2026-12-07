#ifndef LCS_H
#define LCS_H

#include <stddef.h>

typedef struct {
    char *word;      /* Lowercased word token */
    char *original;  /* Original casing token */
} WordToken;

typedef struct {
    WordToken *items;
    size_t count;
    size_t capacity;
} TokenList;

typedef struct {
    size_t words1_count;
    size_t words2_count;
    size_t lcs_length;
    int percentage;
    int *matched1;   /* Boolean array of length words1_count */
    int *matched2;   /* Boolean array of length words2_count */
} LcsResult;

/* Reads an entire text file into a heap-allocated NUL-terminated buffer. Returns NULL on error. */
char *read_entire_file(const char *path, size_t *out_len);

/* Extracts alphanumeric/underscore word tokens (\w+) from text. */
int tokenize_words(const char *text, TokenList *out_list);

/* Frees all memory owned by a TokenList. */
void free_token_list(TokenList *list);

/* Computes word-level LCS similarity between two TokenLists. Returns 0 on success, -1 on OOM. */
int compute_lcs(const TokenList *t1, const TokenList *t2, LcsResult *out_res);

/* Frees all memory owned by an LcsResult. */
void free_lcs_result(LcsResult *res);

/* Returns a human-readable similarity level string. */
const char *similarity_level(int percentage);

#endif /* LCS_H */
