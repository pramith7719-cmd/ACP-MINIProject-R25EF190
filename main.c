/*
 * ACP Mini Project - ASCII Graphics Editor
 * Name: Pramith | Roll No: R25EF190
 * Subject: Advanced C Programming (ACP)
 *
 * Description:
 *   A terminal-based 2D ASCII graphics editor that supports
 *   drawing shapes, freehand input, canvas management,
 *   undo/redo, file save/load, and flood fill.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "canvas.h"
#include "shapes.h"
#include "fileio.h"
#include "undo.h"

void print_menu() {
    printf("\n========================================\n");
    printf("     ASCII Graphics Editor v1.0\n");
    printf("     Name: Pramith | Roll No: R25EF190\n");
    printf("========================================\n");
    printf(" 1. New Canvas\n");
    printf(" 2. Display Canvas\n");
    printf(" 3. Draw Point\n");
    printf(" 4. Draw Horizontal Line\n");
    printf(" 5. Draw Vertical Line\n");
    printf(" 6. Draw Rectangle (outline)\n");
    printf(" 7. Draw Filled Rectangle\n");
    printf(" 8. Draw Triangle\n");
    printf(" 9. Flood Fill Region\n");
    printf("10. Erase Point\n");
    printf("11. Clear Canvas\n");
    printf("12. Undo Last Action\n");
    printf("13. Redo Last Undone Action\n");
    printf("14. Save Canvas to File\n");
    printf("15. Load Canvas from File\n");
    printf("16. Canvas Info\n");
    printf(" 0. Exit\n");
    printf("========================================\n");
    printf("Enter choice: ");
}

int main() {
    Canvas *canvas = NULL;
    UndoStack *undo = create_undo_stack(50);
    int choice;
    int x, y, x2, y2, w, h;
    char ch;
    char filename[256];

    printf("\nWelcome to ASCII Graphics Editor\n");
    printf("Name: Pramith | Roll No: R25EF190 | ACP Mini Project\n");

    /* Create a default canvas on startup */
    canvas = create_canvas(30, 60);
    if (!canvas) {
        fprintf(stderr, "Failed to create canvas.\n");
        free_undo_stack(undo);
        return 1;
    }
    printf("Default canvas created: 30 rows x 60 cols\n");

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            /* Clear bad input */
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {

        case 0:
            printf("Exiting. Goodbye!\n");
            free_canvas(canvas);
            free_undo_stack(undo);
            return 0;

        case 1:
            printf("Enter rows (5-50): ");
            scanf("%d", &h);
            printf("Enter cols (10-120): ");
            scanf("%d", &w);
            if (h < 5 || h > 50 || w < 10 || w > 120) {
                printf("Invalid dimensions.\n");
                break;
            }
            if (canvas) free_canvas(canvas);
            canvas = create_canvas(h, w);
            clear_undo_stack(undo);
            if (canvas)
                printf("Canvas created: %d rows x %d cols\n", h, w);
            else
                printf("Error creating canvas.\n");
            break;

        case 2:
            if (!canvas) { printf("No canvas. Create one first.\n"); break; }
            display_canvas(canvas);
            break;

        case 3:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter row col char: ");
            scanf("%d %d %c", &y, &x, &ch);
            push_undo(undo, canvas);
            if (draw_point(canvas, y, x, ch))
                printf("Point drawn.\n");
            else
                printf("Out of bounds.\n");
            break;

        case 4:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter row, start_col, end_col, char: ");
            scanf("%d %d %d %c", &y, &x, &x2, &ch);
            push_undo(undo, canvas);
            draw_hline(canvas, y, x, x2, ch);
            printf("Horizontal line drawn.\n");
            break;

        case 5:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter col, start_row, end_row, char: ");
            scanf("%d %d %d %c", &x, &y, &y2, &ch);
            push_undo(undo, canvas);
            draw_vline(canvas, x, y, y2, ch);
            printf("Vertical line drawn.\n");
            break;

        case 6:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter top-left row col, width height, char: ");
            scanf("%d %d %d %d %c", &y, &x, &w, &h, &ch);
            push_undo(undo, canvas);
            draw_rectangle(canvas, y, x, w, h, ch, 0);
            printf("Rectangle drawn.\n");
            break;

        case 7:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter top-left row col, width height, char: ");
            scanf("%d %d %d %d %c", &y, &x, &w, &h, &ch);
            push_undo(undo, canvas);
            draw_rectangle(canvas, y, x, w, h, ch, 1);
            printf("Filled rectangle drawn.\n");
            break;

        case 8:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter apex row col and base width (odd number): ");
            scanf("%d %d %d", &y, &x, &w);
            push_undo(undo, canvas);
            draw_triangle(canvas, y, x, w);
            printf("Triangle drawn.\n");
            break;

        case 9:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter row col fill_char: ");
            scanf("%d %d %c", &y, &x, &ch);
            push_undo(undo, canvas);
            flood_fill(canvas, y, x, ch);
            printf("Flood fill done.\n");
            break;

        case 10:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter row col to erase: ");
            scanf("%d %d", &y, &x);
            push_undo(undo, canvas);
            draw_point(canvas, y, x, ' ');
            printf("Point erased.\n");
            break;

        case 11:
            if (!canvas) { printf("No canvas.\n"); break; }
            push_undo(undo, canvas);
            clear_canvas(canvas);
            printf("Canvas cleared.\n");
            break;

        case 12:
            if (!canvas) { printf("No canvas.\n"); break; }
            if (undo_action(undo, canvas))
                printf("Undo successful.\n");
            else
                printf("Nothing to undo.\n");
            break;

        case 13:
            if (!canvas) { printf("No canvas.\n"); break; }
            if (redo_action(undo, canvas))
                printf("Redo successful.\n");
            else
                printf("Nothing to redo.\n");
            break;

        case 14:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Enter filename to save (e.g. output.txt): ");
            scanf("%s", filename);
            if (save_canvas(canvas, filename))
                printf("Canvas saved to '%s'.\n", filename);
            else
                printf("Error saving file.\n");
            break;

        case 15:
            printf("Enter filename to load: ");
            scanf("%s", filename);
            {
                Canvas *loaded = load_canvas(filename);
                if (loaded) {
                    if (canvas) free_canvas(canvas);
                    canvas = loaded;
                    clear_undo_stack(undo);
                    printf("Canvas loaded from '%s'.\n", filename);
                } else {
                    printf("Error loading file.\n");
                }
            }
            break;

        case 16:
            if (!canvas) { printf("No canvas.\n"); break; }
            printf("Canvas: %d rows x %d cols\n", canvas->rows, canvas->cols);
            printf("Undo stack depth: %d / %d\n", undo->top + 1, undo->max_size);
            break;

        default:
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
