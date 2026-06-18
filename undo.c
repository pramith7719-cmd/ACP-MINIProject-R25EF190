/*
 * undo.c - Undo/Redo using canvas snapshots
 * ACP Mini Project | Name: Pramith | Roll No: R25EF190
 */

#include <stdlib.h>
#include <string.h>
#include "../include/canvas.h"
#include "../include/undo.h"

UndoStack *create_undo_stack(int max_size) {
    UndoStack *us = (UndoStack *)malloc(sizeof(UndoStack));
    if (!us) return NULL;
    us->top         = -1;
    us->undo_count  = 0;
    us->redo_count  = 0;
    us->max_size    = (max_size > MAX_UNDO) ? MAX_UNDO : max_size;
    return us;
}

void free_undo_stack(UndoStack *us) {
    if (us) free(us);
}

void clear_undo_stack(UndoStack *us) {
    if (!us) return;
    us->top        = -1;
    us->undo_count = 0;
    us->redo_count = 0;
}

void push_undo(UndoStack *us, const Canvas *c) {
    if (!us || !c) return;

    /* Shift everything down if full */
    if (us->undo_count == us->max_size) {
        int i;
        for (i = 0; i < us->max_size - 1; i++)
            copy_canvas(&us->snapshots[i], &us->snapshots[i + 1]);
        us->top = us->max_size - 2;
        us->undo_count = us->max_size - 1;
    }

    us->top++;
    copy_canvas(&us->snapshots[us->top], c);
    us->undo_count++;
    us->redo_count = 0; /* clear redo on new action */
}

int undo_action(UndoStack *us, Canvas *c) {
    if (!us || !c || us->top < 0) return 0;

    /* Save current state for redo */
    if (us->redo_count < us->max_size) {
        copy_canvas(&us->redo_buf[us->redo_count], c);
        us->redo_count++;
    }

    copy_canvas(c, &us->snapshots[us->top]);
    us->top--;
    us->undo_count--;
    return 1;
}

int redo_action(UndoStack *us, Canvas *c) {
    if (!us || !c || us->redo_count <= 0) return 0;

    us->redo_count--;
    copy_canvas(c, &us->redo_buf[us->redo_count]);
    return 1;
}
