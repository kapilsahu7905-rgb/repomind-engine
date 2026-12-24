# RepoMind Engine

A codebase intelligence platform combining a custom C++ 
search engine, hybrid retrieval, dependency analysis, 
and Retrieval-Augmented Generation (RAG).

## Objectives

- Build a high-performance code search engine.
- Implement core information retrieval algorithms.
- Enable semantic search across software repositories.
- Generate grounded AI answers with source citations.
- Benchmark retrieval accuracy and system performance.

## Technology Stack

- C++17
- Python
- CMake
- Git

## Project Status

Under active development.
## Phase 1 demo

Build with a C++17 compiler and CMake 3.16 or newer.

```sh
cmake -S . -B build
cmake --build build
(cd build && ctest --output-on-failure)
echo "int sum" | ./build/repomind
```

The demo indexes three in-memory snippets (0 = int main return,
1 = int sum return, 2 = void print sum). The sample query ranks 1 first,
then 0 and 2. Use `./build/repomind and` or `./build/repomind or` for
unranked Boolean matches. Each invocation reads one line.

Tokens preserve case and underscores. Adding an existing ID replaces its text.
For each distinct matching query token, the score adds its count divided by
document length in tokens, multiplied by `1 + ln((N + 1)/(df + 1))`.
N counts indexed IDs including empty documents. df counts documents containing
the token. Equal scores use ascending document ID. Unknown terms contribute zero.
Repository file ingestion is planned for a later phase.
