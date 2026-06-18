#ifndef UNDO_H
#define UNDO_H

/*
 * undo.h - Undo/Redo stack using canvas snapshots
 * ACP Mini Project | Name: Pramith | Roll No: R25EF190
 */

#include "canvas.h"

#define MAX_UNDO 50

typedef struct {
    Canvas snapshots[MAX_UNDO]; /* ring buffer of past states  */
    Canvas redo_buf[MAX_UNDO];  /* redo states                 */
    int top;                    /* index of most-recent undo   */
    int undo_count;
    int redo_count;
    int max_size;
} UndoStack;

UndoStack *create_undo_stack(int max_size);
void       free_undo_stack(UndoStack *us);
void       clear_undo_stack(UndoStack *us);

/* Save current canvas state before a mutation */
void push_undo(UndoStack *us, const Canvas *c);

/* Restore previous state into c; returns 1 on success */
int undo_action(UndoStack *us, Canvas *c);

/* Re-apply undone state; returns 1 on success */
int redo_action(UndoStack *us, Canvas *c);

#endif /* UNDO_H */
