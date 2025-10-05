#include <ncurses.h>

int main() {
    initscr();
    keypad(stdscr, TRUE);
    cbreak();
    noecho();
    
    int c; 
    int row = 0;
    int col = 0;
    
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);
    
    while(1) {
        // Status bar
        attron(A_REVERSE);
        mvhline(max_y - 1, 0, ' ', max_x);
        mvprintw(max_y - 1, 0, " Arrow keys to move | Type to insert | q to quit | Row: %d Col: %d", row + 1, col + 1);
        attroff(A_REVERSE);
        
        // Move cursor to current position
        move(row, col);
        refresh();
        
        c = getch();
        
        if (c == 'q') {
            break;
        }
        
        switch(c) {
            case KEY_UP:
                if (row > 0) {
                    row--;
                }
                break;
                
            case KEY_DOWN:
                if (row < max_y - 2) {
                    row++;
                }
                break;
                
            case KEY_LEFT:
                if (col > 0) {
                    col--;
                }
                break;
                
            case KEY_RIGHT:
                if (col < max_x - 1) {
                    col++;
                }
                break;
                
            case KEY_BACKSPACE:
            case 127:
                if (col > 0) {
                    col--;
                    mvprintw(row, col, " ");
                }
                break;
                
            case '\n':
            case KEY_ENTER:
                col = 0;
                if (row < max_y - 2) {
                    row++;
                }
                break;
                
            default:
                if (c >= 32 && c <= 126) {
                    mvprintw(row, col, "%c", c);
                    col++;
                    
                    if (col >= max_x) {
                        col = 0;
                        if (row < max_y - 2) {
                            row++;
                        }
                    }
                }
                break;
        }
    }
    
    // Goodbye message
    attron(A_REVERSE);
    mvhline(max_y - 1, 0, ' ', max_x);
    mvprintw(max_y - 1, 0, " You pressed 'q'. Goodbye!");
    attroff(A_REVERSE);
    refresh();
    getch();
    
    endwin();
    return 0;
}