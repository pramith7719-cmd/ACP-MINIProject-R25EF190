/*
 * canvas.c - Canvas implementation
 * ACP Mini Project | Name: Pramith | Roll No: R25EF190
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/canvas.h"

Canvas *create_canvas(int rows, int cols) {
    if (rows < 1 || rows > MAX_ROWS || cols < 1 || cols > MAX_COLS)
        return NULL;

    Canvas *c = (Canvas *)malloc(sizeof(Canvas));
    if (!c) return NULL;

    c->rows = rows;
    c->cols = cols;
    clear_canvas(c);
    return c;
}

void free_canvas(Canvas *c) {
    if (c) free(c);
}

void clear_canvas(Canvas *c) {
    int i, j;
    if (!c) return;
    for (i = 0; i < c->rows; i++) {
        for (j = 0; j < c->cols; j++)
            c->grid[i][j] = DEFAULT_CHAR;
        c->grid[i][c->cols] = '\0';
    }
}

void copy_canvas(Canvas *dst, const Canvas *src) {
    if (!dst || !src) return;
    dst->rows = src->rows;
    dst->cols = src->cols;
    memcpy(dst->grid, src->grid, sizeof(src->grid));
}

void display_canvas(const Canvas *c) {
    int i, j;
    if (!c) { printf("(no canvas)\n"); return; }

    /* Top border */
    printf("+");
    for (j = 0; j < c->cols; j++) printf("-");
    printf("+\n");

    for (i = 0; i < c->rows; i++) {
        printf("|");
        for (j = 0; j < c->cols; j++)
            putchar(c->grid[i][j]);
        printf("|\n");
    }

    /* Bottom border */
    printf("+");
    for (j = 0; j < c->cols; j++) printf("-");
    printf("+\n");
    printf("(%d rows x %d cols)\n", c->rows, c->cols);
}

int in_bounds(const Canvas *c, int row, int col) {
    return (c && row >= 0 && row < c->rows && col >= 0 && col < c->cols);
}

int draw_point(Canvas *c, int row, int col, char ch) {
    if (!in_bounds(c, row, col)) return 0;
    c->grid[row][col] = ch;
    return 1;
}

char get_point(const Canvas *c, int row, int col) {
    if (!in_bounds(c, row, col)) return '\0';
    return c->grid[row][col];
}
