#include "lcs.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_identical_texts(void) {
    TokenList t1, t2;
    LcsResult res;
    assert(tokenize_words("Dynamic programming solves complex problems.", &t1) == 0);
    assert(tokenize_words("Dynamic programming solves complex problems.", &t2) == 0);
    assert(compute_lcs(&t1, &t2, &res) == 0);
    assert(res.lcs_length == 5);
    assert(res.percentage == 100);
    free_lcs_result(&res);
    free_token_list(&t1);
    free_token_list(&t2);
}

static void test_case_insensitive_and_punctuation(void) {
    TokenList t1, t2;
    LcsResult res;
    assert(tokenize_words("Hello, World! C is fast.", &t1) == 0);
    assert(tokenize_words("hello world c is fast", &t2) == 0);
    assert(compute_lcs(&t1, &t2, &res) == 0);
    assert(res.lcs_length == 5);
    assert(res.percentage == 100);
    free_lcs_result(&res);
    free_token_list(&t1);
    free_token_list(&t2);
}

static void test_disjoint_texts(void) {
    TokenList t1, t2;
    LcsResult res;
    assert(tokenize_words("alpha beta gamma", &t1) == 0);
    assert(tokenize_words("one two three four", &t2) == 0);
    assert(compute_lcs(&t1, &t2, &res) == 0);
    assert(res.lcs_length == 0);
    assert(res.percentage == 0);
    free_lcs_result(&res);
    free_token_list(&t1);
    free_token_list(&t2);
}

static void test_empty_text(void) {
    TokenList t1, t2;
    LcsResult res;
    assert(tokenize_words("", &t1) == 0);
    assert(tokenize_words("some words here", &t2) == 0);
    assert(compute_lcs(&t1, &t2, &res) == 0);
    assert(res.lcs_length == 0);
    assert(res.percentage == 0);
    free_lcs_result(&res);
    free_token_list(&t1);
    free_token_list(&t2);
}

static void test_partial_overlap(void) {
    TokenList t1, t2;
    LcsResult res;
    /* 4 words each, 2 common in order ("quick", "fox") -> 2*2/(4+4) = 50% */
    assert(tokenize_words("the quick brown fox", &t1) == 0);
    assert(tokenize_words("a quick red fox", &t2) == 0);
    assert(compute_lcs(&t1, &t2, &res) == 0);
    assert(res.lcs_length == 2);
    assert(res.percentage == 50);
    assert(strcmp(similarity_level(res.percentage), "Moderate similarity") == 0);
    free_lcs_result(&res);
    free_token_list(&t1);
    free_token_list(&t2);
}

int main(void) {
    test_identical_texts();
    test_case_insensitive_and_punctuation();
    test_disjoint_texts();
    test_empty_text();
    test_partial_overlap();
    printf("All LCS unit tests passed!\n");
    return 0;
}
