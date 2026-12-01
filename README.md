# Patricia Trie Dictionary

A C implementation of a **bitwise Patricia trie** (Practical Algorithm to Retrieve Information Coded in Alphanumeric) dictionary for indexing and querying 35-column CSV records by address/key (`EZI_ADD`, column index 1).

When an exact match is not found, the trie falls back to a **closest-match scan** using Levenshtein edit distance to return the nearest key(s).

## Features

- **Bitwise Patricia Trie (`ptree`)**: Stores compressed bit-level stems (`stem`, `stem_len`), giving $O(\text{key length})$ insertion and exact lookup.
- **Duplicate Key Support**: Each leaf/node stores a singly linked list (`list_t`) of all records sharing the same key.
- **Fuzzy / Closest-Match Fallback**: If a query key is not in the trie, traverses the subtree at the point of divergence and selects the record(s) with minimum edit distance.
- **Comparison Metrics**: Reports bit comparisons (`b`), node comparisons (`n`), and string comparisons (`s`) to `stdout` for each query.

## Project Structure

```text
PatriciaTrieDict/
├── include/            # Header files
│   ├── bit.h           # Bit manipulation, stem extraction, edit distance
│   ├── linklist.h      # Singly linked list for records
│   ├── ptree.h         # Patricia trie node & operations
│   ├── record.h        # CSV record parsing and formatting
│   └── search_output.h # Search result & comparison tracking
├── src/                # C source files
│   ├── main.c
│   ├── bit.c
│   ├── linklist.c
│   ├── ptree.c
│   ├── record.c
│   └── search_output.c
├── data/               # Sample 35-column CSV datasets
│   ├── dataset_1.csv
│   ├── dataset_2.csv
│   ├── dataset_22.csv
│   ├── dataset_1067.csv
│   └── dense_words_35_columns.csv
├── tests/              # Sample query input files
│   ├── test2.in
│   ├── test22.in
│   └── testpart1067.in
├── Makefile
└── .gitignore
```

## Build

Requires `gcc` and `make`:

```bash
make
```

This compiles object files into `build/` and produces the `dict2` executable in the project root.

To clean build artifacts:

```bash
make clean
```

## Usage

```bash
./dict2 <mode> <input_csv> <output_file>
```

- `<mode>`: Dictionary mode (`2` for Patricia trie).
- `<input_csv>`: Path to a 35-column CSV dataset (keys are read from the second column, `EZI_ADD`).
- `<output_file>`: Path where matched records are written.
- **Queries**: Read line-by-line from `stdin` (one key per line).

## Examples

### 1. Exact & Multi-Record Lookup (`dataset_22.csv`)

Run with the provided test input `tests/test22.in`:

```bash
./dict2 2 data/dataset_22.csv output22.txt < tests/test22.in
```

**Expected `stdout`:**

```text
18 PROFESSORS WALK PARKVILLE 3052 --> 1 records found - comparisons: b272 n3 s1
783 SWANSTON STREET PARKVILLE 3052 --> 1 records found - comparisons: b280 n2 s1
230 GRATTAN STREET PARKVILLE 3052 --> 20 records found - comparisons: b272 n3 s1
```

Matched records are written to `output22.txt` in the format:

```text
18 PROFESSORS WALK PARKVILLE 3052
--> PFI: 422335994 || EZI_ADD: 18 PROFESSORS WALK PARKVILLE 3052 || ... || x: 144.96013 || y: -37.79772 ||
```

### 2. Closest-Match Fallback (`dataset_1067.csv`)

`tests/testpart1067.in` queries `151 0`, which is not an exact address in `data/dataset_1067.csv`. The trie falls back to edit-distance matching:

```bash
./dict2 2 data/dataset_1067.csv output1067.txt < tests/testpart1067.in
```

**Expected `stdout`:**

```text
151 0 --> 1 records found - comparisons: b34 n17 s1
```

And `output1067.txt` contains the closest match (`151 BARRY STREET CARLTON 3053`).

### 3. Dense Word Keys (`dense_words_35_columns.csv`)

```bash
./dict2 2 data/dense_words_35_columns.csv output2.txt < tests/test2.in
```

**Expected `stdout`:**

```text
cathode --> 1 records found - comparisons: b64 n9 s1
```

### 4. Interactive Mode

You can also type queries directly into `stdin` (press `Ctrl+D` to finish):

```bash
./dict2 2 data/dataset_2.csv output.txt
18 PROFESSORS WALK PARKVILLE 3052
```
