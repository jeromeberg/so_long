# so_long

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![42](https://img.shields.io/badge/42-000000?style=for-the-badge&logo=42&logoColor=white)
![Grade: 100%](https://img.shields.io/badge/Grade-100%25-brightgreen?style=for-the-badge)

A small 2D game in C built with MinilibX. 

The goal is to collect all the eggs and reach the exit chest.

The project covers keyboard event handling, texture rendering and map parsing.

![so_long](./assets/so_long.png)

## Instructions

### Prerequisites

- OS: Linux or MacOS
- make
- cc
- [MinilibX](https://github.com/42paris/minilibx-linux) (use `make mlx` to clone it)
- X11 or [xquartz](https://www.xquartz.org/) on MacOS (to use minilibx-linux)

### Quick Start

```bash
# 1. Clone MinilibX from 42 repo
make mlx

# 2. Compile
make

# 3. Start game
./so_long <map.ber> 
# e.g.: maps/subject.ber
```

### Controls

| Key     | Action        |
|---------|---------------|
| **W**   | Move forward  |
| **A**   | Move left     |
| **S**   | Move backward |
| **D**   | Move right    |
| **ESC** | Exit game     |

### Commands

```bash
make        # compile
make debug  # compile (debug mode)
make mlx    # clone mlx
make clean  # remove objects
make fclean # remove objects and executable
make re     # clean and recompile
```