// Initialization

/*
Koppla alla ports

SW1: pause game, endast enabled under spel
SW4: Mute/play sound - Always available
Jobba med interrupts med dessa, alt ta deras värde och använd det

BTN1: select/ player2 up 
BTN2: next option / player2 down
BTN3: nav left / player1 down 
BTN4: nav right / player1 up

In playing mode, disable BTN3 and BTN4 when playing with an AI

*/

// play = 0;
// mainScreen = 1;


void main() {
    displayStartScreen(); // Sida med egen pong logo och våra namn på botten
    delay(5);
    displaymainScreen();         
    saveData();
    displayEndingScreen();
}

void displayStartScreen() {

    loop = 1;
    // Volatile pointer to player mode and difficulty. Following are defaults
    gameMode = twoPlayer; 
    difficulty = easy;

    while(loop = 1) { // ensures that the buttons have a specific usage
        // Display options play, mode, highscores and exit. 
        // Om tid: display eventual moving backround
        // If sound is on: music sign on the upper right. If not: cross over sound

        // Navigate to right option (BTN4 increments count with 1, BTN3 with 1, count mod 3 gives option as 1, 2, 3 or 4 and is counted when select (BTN1) is pushed.  

        // Inputs: SW4, all BTNs
        // Output: LEDs flashing

        if (option = 1) { 
            playGame(gameMode, difficulty);
        }
        if (option = 2) { 
            gameModes();
        }
        if (option = 3) { 
            highScores();
        }
        if (option = 4) {
            loop = 0;
        }   
    }
}

void playGame(String mode, int difficulty) {
    // Initialize game and screen
    play = 1;
    startingSpeed = difficulty * 3;
     = 0;
    
    while(play = 1) {
        // display score 
        displayScore = score;
        // play game
        // Use inputs from buttons from players and move racket accordingly

        // each time ball hits racket, increment player score with 1
        // let ball move, fix trajectory!

        // if ball hits edges, play = 0.

        // Let SW1 interrupt to pause
        if(SW1 = 1) {
            // freeze game and display (You have paused the screen. Toggle SW1 to continue playing)
        }
    }

    // depending on which wall was hit, opposite player wins. 
    winner = ...;

    checkIfScoreIsNewHighscore(score, pointer);
    
    if(pointer = 1) {
        setNewHighScore(); 
    }

    mainScreen();
}

void checkIfScoreIsNewHighscore(int score, pointer) {
    pointer = 0;
    for(i = 0; i <= 10, i++) {
        if(score > highscoreList[i]) {
            pointer = 1;
            break;
        }
    }
}

void setNewHighScore() {
    // display congratulations! You have a new highscore!
    // add highscore to list at the right position
} 


highScores() {
    interrupt = 0;
    // Display top of highscore screen

    while(interrupt = 0) {
    // Enable input from BTN4 (up), BTN3 (down) and anything else as exit? Or one specific button/switch? 
    // Better to use button as it won't exit if not pressed, like switch does. 

    if (BTN = 1) {
        interrupt = 1;
    }
    }
    // alt proper interrupt handling

    mainScreen();
}

// Note to be careful of what switch does what. Do not let a switch interrupt anything anywhere else than its own screen. 
