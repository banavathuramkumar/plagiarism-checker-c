CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -O2 -Iinclude
LDFLAGS = -lm

SRC = src/lcs.c src/main.c

all: plagiarism_checker

plagiarism_checker: $(SRC) include/lcs.h
	$(CC) $(CFLAGS) $(SRC) -o plagiarism_checker $(LDFLAGS)

clean:
	rm -f plagiarism_checker plagiarism_checker.exe
