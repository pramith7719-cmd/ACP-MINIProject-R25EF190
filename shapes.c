/*
 * shapes.c - Shape drawing implementations
 * ACP Mini Project | Name: Pramith | Roll No: R25EF190
 */

#include <stdlib.h>
#include "../include/canvas.h"
#include "../include/shapes.h"

void draw_hline(Canvas *c, int row, int col1, int col2, char ch) {
    int j;
    if (!c) return;
    if (col1 > col2) { int t = col1; col1 = col2; col2 = t; }
    for (j = col1; j <= col2; j++)
        draw_point(c, row, j, ch);
}

void draw_vline(Canvas *c, int col, int row1, int row2, char ch) {
    int i;
    if (!c) return;
    if (row1 > row2) { int t = row1; row1 = row2; row2 = t; }
    for (i = row1; i <= row2; i++)
        draw_point(c, i, col, ch);
}

void draw_rectangle(Canvas *c, int top, int left, int width, int height, char ch, int filled) {
    int i, j;
    if (!c || width <= 0 || height <= 0) return;

    if (filled) {
        for (i = top; i < top + height; i++)
            for (j = left; j < left + width; j++)
                draw_point(c, i, j, ch);
    } else {
        /* Top and bottom edges */
        draw_hline(c, top,            left, left + width - 1, ch);
        draw_hline(c, top + height - 1, left, left + width - 1, ch);
        /* Left and right edges */
        draw_vline(c, left,           top, top + height - 1, ch);
        draw_vline(c, left + width - 1, top, top + height - 1, ch);
    }
}

/*
 * draw_triangle: draws a simple downward-pointing pyramid
 * apex at (apex_row, apex_col), base_width should be odd for symmetry
 */
void draw_triangle(Canvas *c, int apex_row, int apex_col, int base_width) {
    int level, half, start, end, i;
    if (!c || base_width < 1) return;

    half = base_width / 2;
    for (level = 0; level <= half; level++) {
        start = apex_col - level;
        end   = apex_col + level;
        /* Left and right slant */
        draw_point(c, apex_row + level, start, '/');
        draw_point(c, apex_row + level, end,   '\\');
        /* Fill interior with spaces or dots */
        for (i = start + 1; i < end; i++)
            draw_point(c, apex_row + level, i, '.');
    }
    /* Base line */
    draw_hline(c, apex_row + half, apex_col - half, apex_col + half, '-');
}

/* Iterative flood fill using a simple stack */
#define FILL_STACK_MAX (MAX_ROWS * MAX_COLS)

typedef struct { int r, c; } Point;

void flood_fill(Canvas *c, int row, int col, char fill_char) {
    char target;
    Point *stack;
    int top = 0;

    if (!c || !in_bounds(c, row, col)) return;

    target = get_point(c, row, col);
    if (target == fill_char) return; /* nothing to do */

    stack = (Point *)malloc(FILL_STACK_MAX * sizeof(Point));
    if (!stack) return;

    stack[top].r = row;
    stack[top].c = col;
    top++;

    while (top > 0) {
        Point p;
        top--;
        p = stack[top];

        if (!in_bounds(c, p.r, p.c)) continue;
        if (get_point(c, p.r, p.c) != target) continue;

        draw_point(c, p.r, p.c, fill_char);

        if (top + 4 < FILL_STACK_MAX) {
            stack[top].r = p.r - 1; stack[top].c = p.c;     top++;
            stack[top].r = p.r + 1; stack[top].c = p.c;     top++;
            stack[top].r = p.r;     stack[top].c = p.c - 1; top++;
            stack[top].r = p.r;     stack[top].c = p.c + 1; top++;
        }
    }

    free(stack);
}
