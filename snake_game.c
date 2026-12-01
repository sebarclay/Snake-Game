#include <curses.h>
#include <locale.h> // Includes emojis in the terminal
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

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


// Draws the snake and apple on screen
void draw_snake(Position head, Position apple) {

    mvprintw(21, 0, "Score: %d", score);

    // Draws the apple emoji 
     mvaddstr(apple.y, apple.x * 2, "🍎");

    // Draws each body segment using the green circle emoji 
    for (int i = 0; i < snake_length; i++) {
        mvaddstr(segments[i].y, segments[i].x * 2, "🟢");
    }
    mvaddstr(head.y, head.x * 2, "🟢"); // Draws the snake head
}


// Main function
int main(){

    setlocale(LC_ALL, ""); // Allows for the terminal to display emojis
    int screen_width = 20; // Sets game area width
    int screen_height = 20; // Sets game area height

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
        player_input(win, &dir); // Check key the player inputs
        update_snake(&head, dir); // Function to update the snake's position

        // Checks if the snake touches the apple
        if (head.x == apple.x && head.y == apple.y) {
            // Increases the body by one
            snake_length++;
            score++; 
            // Generates new apple position
            spawn_apple(&apple, screen_width, screen_height);
        }

        erase(); // erases the previous screen drawing
        draw_snake(head, apple); // Draws the updated snake and apple position
        refresh(); // Displays the updated screen
        usleep(125000); // Pauses snake before moving again in microseconds (smoother movement)
    
    }

    endwin(); // Closes the terminal

    return 0; // Ends the program
}