CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -O2 -Iinclude
LDFLAGS = -lm

SRC = src/lcs.c src/main.c
TEST_SRC = src/lcs.c tests/test_lcs.c

all: plagiarism_checker

plagiarism_checker: $(SRC) include/lcs.h
	$(CC) $(CFLAGS) $(SRC) -o plagiarism_checker $(LDFLAGS)

test: $(TEST_SRC) include/lcs.h
	$(CC) $(CFLAGS) $(TEST_SRC) -o test_lcs $(LDFLAGS)
	./test_lcs

clean:
	rm -f plagiarism_checker plagiarism_checker.exe test_lcs test_lcs.exe
