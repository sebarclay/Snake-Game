#include <curses.h>

// Function that will be used to initialize the screen
//WINDOW initialize_screen()


int main(){

    // Screen length and width (20x20)
    int screen_width = 20;
    int screen_height = 20;

    // intialize screen
    WINDOW *win = initscr();

    // take player input
    keypad(win, true); 
    nodedelay(win, true); // Keeps running without input
    curs_set(0); // hides cursor


    //snake





    return 0
}