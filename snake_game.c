#include <curses.h>
#include <locale.h> // Includes emojis in the terminal
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h> 

// Creates structure that holds the x and y coordinates (SB)
typedef struct{
    int x; // Horizontal 
    int y; // Vertical
} Position; // data type that labels the position x,y

// Tracks the snake's length
int snake_length = 2;

// Tracks the player score
int score = 0;

// Creates array to store each snake segment
Position segments[100];


// Function that used to initialize the game (SB)
WINDOW *init_game(){
    //initialize screen
    WINDOW *win = initscr();
    keypad(win, true); // takes player input
    nodelay(win, true); // Keeps running even without user input
    curs_set(0); // hides cursor 
    return win;
    
}


// Function that will handle keyboard input from the player (SB)
void player_input(WINDOW *win, Position *dir) {

    int pressed = wgetch(win);// Checks to see which key the player pressed
    // Check if Escape was pressed
    if (pressed == 27) {
        endwin();
        exit(0);
    }

    if (pressed == KEY_LEFT) { // Checks if the left arrow was pressed
        if (dir->x == 1) // Prevents snake from going in the reverse direction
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


// Function to update the snake's position, takes in head and direction
void update_snake(Position *head, Position dir){
    // Moves through the snake body starting at the tail
    for (int i = snake_length - 1; i > 0; i--){
        segments[i] = segments[i-1]; // Copies the previous segment position into current
    }

    segments[0] = *head; // Sets first segment equal to the head
    head->x += dir.x; // points to x, moves the head direction horizontally
    head->y += dir.y; // points to y, moves the head direction vertically
}


// Function to generate the random apple position (SB)
void spawn_apple(Position *apple, int screen_width, int screen_height){

    apple->x = rand() % screen_width; // Generates random horizontal position
    apple->y = rand() % screen_height; // Generates random vertical position

    //Checks if the apple spawned inside of the snake
    for (int i = 0; i <= snake_length; i++) {
        // Compares the apple position with each snake segment
        if (apple->x == segments[i].x && apple->y == segments[i].y) {
            // Generate another random position for the apple to spawn within the border parameters
            apple->x = rand() % screen_width;
            apple->y = rand() % screen_height;
            i = -1; // Restart the loop to check the new position
        }
    }
}


void draw_snake(Position head, Position apple, int screen_width, int screen_height) {

    //Draws the border around the playing area
    int border_width = (screen_width + 1) * 2;
    for (int x = 0; x <= border_width; x++) {
        mvaddch(0, x, '-');
        mvaddch(screen_height + 1, x, '-');
    }
    for (int y = 0; y <= screen_height + 1; y++) {
        mvaddch(y, 0, '|');
        mvaddch(y, border_width, '|');
    }
    mvaddch(0, 0, '+');
    mvaddch(0, border_width, '+');
    mvaddch(screen_height + 1, 0, '+');
    mvaddch(screen_height + 1, border_width, '+');

    // score is positioned below the border
    mvprintw(screen_height + 2, 0, "Score: %d", score);

    // offset apple coordinates by 1 to account for border
    mvaddstr(apple.y + 1, (apple.x + 1) * 2, "🍎");

    // offset body and head coordinates by 1 to account for border
    for (int i = 0; i < snake_length; i++) {
        mvaddstr(segments[i].y + 1, (segments[i].x + 1) * 2, "🟢");
    }
    mvaddstr(head.y + 1, (head.x + 1) * 2, "🟢"); // Draws the snake head
}


// Main function
int main(){
    bool wingame = false;
    setlocale(LC_ALL, ""); // Allows for the terminal to display emojis
    int screen_width = 60; // Sets game area width
    int screen_height = 30; // Sets game area height

    srand(time(NULL)); // Initializes random number generation to spawn the random apple position

    // intialize game function
    WINDOW *win = init_game();

    // Creates the snake's head at starting position
    Position head = {2,0};
    // Sets the starting direction
    Position dir = {1,0}; 
    
// Creates the snake's starting body segments
    segments[0] = (Position){1, 0};
    segments[1] = (Position){0, 0};

    // Variable to store the position of the apple
    Position apple;

    // Generates the apple's starting position
    spawn_apple(&apple, screen_width, screen_height);

    // Keep running the game until a collision occurs
    while (1) {
        if (snake_length >= (((2 * screen_width) + (2 * screen_height)) / 2)){
            wingame = true;
            break;
        }
        player_input(win, &dir); // Check key the player inputs
        update_snake(&head, dir); // Function to update the snake's position

        // Ends the game if the snake hits a wall
        if (head.x < 0 || head.x >= screen_width || head.y < 0 || head.y >= screen_height) {
            break;
        }

        //Ends the game if the snake runs into itself
        bool dead = false;
        for (int i = 0; i < snake_length; i++) {
            if (head.x == segments[i].x && head.y == segments[i].y) {
                dead = true;
                break;
            }
        }
        if (dead) {
            break;
        }

        // Checks if the snake touches the apple
        if (head.x == apple.x && head.y == apple.y) {
            // Increases the body by one
            snake_length++;
            score++; 
            // Generates new apple position
            spawn_apple(&apple, screen_width, screen_height);
        }

        erase(); // erases the previous screen drawing
        //passes screen dimensions to draw border
        draw_snake(head, apple, screen_width, screen_height); // Draws the updated snake, apple, and border
        refresh(); // Displays the updated screen
        usleep(125000); // Pauses snake before moving again in microseconds (smoother movement)
    
    }

    endwin(); // Closes the terminal
    // prints final score after ending ncurses
    if(wingame){
        printf("Victory! Final score: %d\n", score);
    }
    else{
        printf("Game over! Final score: %d\n", score);
    }
    return 0; // Ends the program
}