# Installation

## Requirements

- Linux
- A C compiler: `gcc` or `clang`
- `make`
- POSIX threads (part of the standard C library on Linux)

## Build

```bash
git clone https://github.com/sojournerfr/panoramix.git
cd panoramix
make CC=gcc
```

The Makefile uses `epiclang`, Epitech's compiler wrapper, by default. Outside an Epitech environment, pass your own compiler with `CC=gcc` or `CC=clang` as shown above.

The build produces a single binary named `panoramix` at the root of the project.

## Make targets

| Target | Effect |
|---|---|
| `make` | Build the `panoramix` binary |
| `make clean` | Remove the object files |
| `make fclean` | Remove the object files and the binary |
| `make re` | Rebuild everything from scratch |

## Troubleshooting

- **`epiclang: command not found`**: build with `make CC=gcc`.
- **macOS**: the program relies on unnamed POSIX semaphores (`sem_init`), which macOS does not support. Build and run it on Linux, or in a Linux container.
