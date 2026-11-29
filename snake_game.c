#include <curses.h>

// Function that will be used to initialize the game
void init_game(){
    //initialize screen
    WINDOW *win = initscr();

    //take player input
    keypad(win, true);
    nodelay(win, true); // Keeps running without user input
    curse_set(0); // hides cursor 

    return win;
    
}

//build input function

int main(){

    // intialize game function

    //snake





    return 0
}