#include <curses.h>


// Creates structure that holds the x and y coordinates
typedef struct{
    int x; // Horizontal 
    int y; // Vertical
} Position; // data type that labels the position x,y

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

// Function that will handle keyboard input from the player
void player_input(WINDOW *win, Position *dir) {

    int pressed = wgetch(win);// Checks to see which key the player pressed

    if (pressed == KEY_LEFT) { // Checks if the left arrow was pressed
        if (dir->x == 1){} // Prevents snake from going in the reverse direction
        return;
        dir->x = -1; // Sets horizontal direction left 
        dir->y = 0;
    }

    if (pressed == KEY_RIGHT) { // Checks if the right arrow was pressed
        if (dir->x == -1) 
        return;
        dir->x = 1;  
        dir->y = 0;       
    }

    if (pressed == KEY_UP) { // Checks if the up arrow was pressed
        if (dir->y == 1) 
        return; 
        dir->x = 0; 
        dir->y = -1; 
    }

    if (pressed == KEY_DOWN) { // Checks if the down arrow was pressed
        if (dir->y == -1) 
        return; 
        dir->x = 0;  
        dir->y = 1;
    }
}

int main(){

    // intialize game function

    //Call the player_input function





    return 0;
}