#ifndef SHAPES_H
#define SHAPES_H

/*
 * shapes.h - Shape drawing functions
 * ACP Mini Project | Name: Pramith | Roll No: R25EF190
 */

#include "canvas.h"

void draw_hline(Canvas *c, int row, int col1, int col2, char ch);
void draw_vline(Canvas *c, int col, int row1, int row2, char ch);

/* filled=0 for outline, filled=1 for solid */
void draw_rectangle(Canvas *c, int top, int left, int width, int height, char ch, int filled);

/* Right-aligned triangle: apex at (apex_row, apex_col), base width w */
void draw_triangle(Canvas *c, int apex_row, int apex_col, int base_width);

/* Flood fill from (row,col) with fill_char, stops at canvas boundary */
void flood_fill(Canvas *c, int row, int col, char fill_char);

#endif /* SHAPES_H */
