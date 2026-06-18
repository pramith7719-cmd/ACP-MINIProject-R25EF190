#ifndef FILEIO_H
#define FILEIO_H

/*
 * fileio.h - Save and load canvas to/from .txt files
 * ACP Mini Project | Name: Pramith | Roll No: R25EF190
 */

#include "canvas.h"

/* Returns 1 on success, 0 on failure */
int     save_canvas(const Canvas *c, const char *filename);
Canvas *load_canvas(const char *filename);

#endif /* FILEIO_H */
