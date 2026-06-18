/*
 * fileio.c - Save/load canvas to plain text files
 * ACP Mini Project | Name: Pramith | Roll No: R25EF190
 *
 * File format:
 *   Line 1: rows cols
 *   Lines 2..(rows+1): one row of canvas data per line
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/canvas.h"
#include "../include/fileio.h"

int save_canvas(const Canvas *c, const char *filename) {
    FILE *fp;
    int i, j;

    if (!c || !filename) return 0;

    fp = fopen(filename, "w");
    if (!fp) return 0;

    fprintf(fp, "%d %d\n", c->rows, c->cols);
    for (i = 0; i < c->rows; i++) {
        for (j = 0; j < c->cols; j++)
            fputc(c->grid[i][j], fp);
        fputc('\n', fp);
    }

    fclose(fp);
    return 1;
}

Canvas *load_canvas(const char *filename) {
    FILE *fp;
    int rows, cols, i, j;
    Canvas *c;
    char line[MAX_COLS + 4];

    if (!filename) return NULL;

    fp = fopen(filename, "r");
    if (!fp) return NULL;

    if (fscanf(fp, "%d %d\n", &rows, &cols) != 2) {
        fclose(fp);
        return NULL;
    }

    c = create_canvas(rows, cols);
    if (!c) { fclose(fp); return NULL; }

    for (i = 0; i < rows; i++) {
        if (!fgets(line, sizeof(line), fp)) break;
        for (j = 0; j < cols && line[j] && line[j] != '\n'; j++)
            c->grid[i][j] = line[j];
    }

    fclose(fp);
    return c;
}
