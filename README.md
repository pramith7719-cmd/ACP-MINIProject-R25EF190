# ACP Mini Project – ASCII Graphics Editor
**Name:** Pramith  
**Roll No:** R25EF190  
**Subject:** Advanced C Programming (ACP)

---

## Overview
A terminal-based 2D graphics editor written in pure C. The canvas is an in-memory character grid. All drawing operations render ASCII characters. Supports undo/redo, file persistence, and flood fill.

---

## Features
| # | Feature | Description |
|---|---------|-------------|
| 1 | New Canvas | Create a custom-sized blank canvas (up to 50×120) |
| 2 | Draw Point | Place any ASCII character at (row, col) |
| 3 | Horizontal Line | Draw a line across a row |
| 4 | Vertical Line | Draw a line down a column |
| 5 | Rectangle | Outline or filled rectangle |
| 6 | Triangle | Downward-pointing ASCII triangle |
| 7 | Flood Fill | Fill a region with a character (iterative BFS) |
| 8 | Erase | Remove a character (replace with space) |
| 9 | Undo / Redo | Stack-based snapshot undo (up to 50 levels) |
|10 | Save / Load | Persist canvas to `.txt` file |
|11 | Canvas Info | Dimensions and undo depth |

---

## File Structure
```
ACP-MINIProject-R25EF190/
├── Makefile
├── README.md
├── include/
│   ├── canvas.h
│   ├── shapes.h
│   ├── fileio.h
│   └── undo.h
└── src/
    ├── main.c
    ├── canvas.c
    ├── shapes.c
    ├── fileio.c
    └── undo.c
```

---

## How to Compile & Run

### Linux / macOS
```bash
make
./ascii_editor
```

### Windows (GCC / MinGW)
```cmd
gcc -Wall -std=c99 -Iinclude src/main.c src/canvas.c src/shapes.c src/fileio.c src/undo.c -o ascii_editor.exe
ascii_editor.exe
```

---

## Sample Session
```
New canvas: 20 rows x 40 cols
Draw rectangle at (2,5) width=10 height=6 char='#'
Draw triangle at apex (10,20) base=9
Flood fill (3,6) with '.'
Save to output.txt
```

Output:
```
+----------------------------------------+
|                                        |
|                                        |
|     ##########                         |
|     #........#                         |
|     #........#                         |
|     #........#                         |
|     #........#                         |
|     ##########                         |
|                                        |
|                    /\                  |
|                   /  \                 |
|                  / .. \                |
|                 / .... \               |
|                ----------              |
|                                        |
+----------------------------------------+
```

---

## Concepts Demonstrated
- **2D arrays** as a canvas grid
- **Pointers & dynamic memory** (canvas, undo stack)
- **Modular programming** (separate `.h`/`.c` per module)
- **Iterative flood fill** using a heap-allocated stack
- **File I/O** with `fopen`/`fprintf`/`fscanf`
- **Undo/Redo** via canvas snapshot ring buffer

---

*Submitted as part of ACP Mini Project | R25EF190*
