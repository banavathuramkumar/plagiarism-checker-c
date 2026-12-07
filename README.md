# Plagiarism Checker (C Implementation — LCS Algorithm)

A pure **C11** command-line and interactive **Plagiarism Checker** that compares two documents and calculates their similarity percentage using the **Longest Common Subsequence (LCS)** dynamic programming algorithm.

This project is a C-only re-implementation of the original [Plagiarism-Checker](https://github.com/banavathuramkumar/Plagiarism-Checker) web application, preserving the exact word-tokenization and Dice-normalized LCS similarity scoring while removing all Node.js/HTML/CSS/JS dependencies.

---

## Features

- **Pure C11 Standard Library:** Zero external dependencies; compiles cleanly with `-Wall -Wextra -Werror`.
- **Word-Level LCS Algorithm:** Extracts alphanumeric/underscore word tokens (`\w+`), normalizes to lowercase, and computes the exact Longest Common Subsequence using dynamic programming.
- **Similarity Scoring & Classification:**
  - Formula: `percentage = round((2 * LCS_Length) / (Words_Doc1 + Words_Doc2) * 100)`
  - `0% – 40%`: Low similarity
  - `41% – 70%`: Moderate similarity
  - `71% – 100%`: High similarity (Possible plagiarism)
- **Match Highlighting (`--show-matches` / `-m`):** Displays the matched LCS word sequence and highlights matched tokens inline in both documents using `[word]` markers.
- **Two Modes of Operation:**
  - **CLI Mode:** Pass two file paths directly as arguments.
  - **Interactive Menu Mode:** Compare files or inline text snippets interactively.
- **Unit Test Suite:** Includes automated tests covering identical, case-insensitive, disjoint, empty, and partially overlapping inputs.

---

## Project Structure

```text
plagiarism-checker-c/
├── include/
│   └── lcs.h             # Public types & LCS API declarations
├── src/
│   ├── lcs.c             # Tokenizer, DP LCS solver, backtracking, file reader
│   └── main.c            # CLI & interactive menu interface
├── tests/
│   └── test_lcs.c        # Unit test suite
├── samples/
│   ├── test1.txt         # Sample document 1
│   └── test2.txt         # Sample document 2
├── Makefile              # Build & test targets
├── .gitignore
└── README.md
```

---

## Build & Run

### Using `gcc` directly

```bash
gcc -Wall -Wextra -Werror -std=c11 -O2 -Iinclude src/lcs.c src/main.c -o plagiarism_checker -lm
```

### Using `make`

```bash
make
```

### Run in CLI Mode

```bash
./plagiarism_checker samples/test1.txt samples/test2.txt
```

To also display matched words and inline `[word]` highlights:

```bash
./plagiarism_checker --show-matches samples/test1.txt samples/test2.txt
```

### Run in Interactive Mode

```bash
./plagiarism_checker
```

---

## Running Unit Tests

```bash
gcc -Wall -Wextra -Werror -std=c11 -O2 -Iinclude src/lcs.c tests/test_lcs.c -o test_lcs -lm
./test_lcs
```

Or with `make`:

```bash
make test
```

---

## Author

**Banavathu Ramkumar**  
- GitHub: [banavathuramkumar](https://github.com/banavathuramkumar)
- Email: `banavathuramkumar@gmail.com`
