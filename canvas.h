#ifndef CANVAS_H
#define CANVAS_H

/*
 * canvas.h - Canvas data structure and core operations
 * ACP Mini Project | Name: Pramith | Roll No: R25EF190
 */

#define MAX_ROWS 50
#define MAX_COLS 120
#define DEFAULT_CHAR ' '

typedef struct {
    int rows;
    int cols;
    char grid[MAX_ROWS][MAX_COLS + 1]; /* +1 for null terminator per row */
} Canvas;

/* Canvas lifecycle */
Canvas *create_canvas(int rows, int cols);
void    free_canvas(Canvas *c);
void    clear_canvas(Canvas *c);
void    copy_canvas(Canvas *dst, const Canvas *src);

/* Display */
void display_canvas(const Canvas *c);

/* Pixel-level access */
int  draw_point(Canvas *c, int row, int col, char ch);
char get_point(const Canvas *c, int row, int col);
int  in_bounds(const Canvas *c, int row, int col);

#endif /* CANVAS_H */
