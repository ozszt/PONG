/**
 * Functions related to displaying and storing highscores of players.
 * Modified by Chloe Wabingga, 2023-11-28
*/

#include "highscore.h"

static char letter[26] = { "ABCDEFGHIJKLMNOPQRSTUVWXYZ" };


/**
 * 
*/

/**
 * BUG: Allows scrolling further beyond A and Z
*/
void set_initials(int rank) {
    display_clear();
    strcpy(&winner.name,"");
    strcpy(initials,"");

    display_string(1,1, "Initials:");
    display_line(79,83,9); 
    display_line(86,90,9);
    display_line(93,97,9);  
    display_update();

    int i = 0;
    int j = 0;
    int x = 70;

    while (j < 3)
        {
            char c = letter[i];
            display_string(1,20,&c);
            display_update();

            /* Next letter */
            if (btn2() == 1)
            {
                display_clear_page(4);
                display_clear_page(3);
                i++;
                c = letter[i];
                delay(250);
            }
            
            /* Previous letter */
            if (btn3() == 1)
            {
                display_clear_page(4);
                display_clear_page(3);
                i--;
                c = letter[i];
                delay(250);
            }

            /* Confirm */
            if (btn4() == 1)
            {
                strncat(initials, &c, 1);
                j++;
                x = x + 7;
                display_string(x,1,&c);
                display_update();
                delay(250);
            }

        }

        /* Confirmation screen */
        strcpy(&winner.name,initials);
        display_clear();
        display_string(1,1,"Confirm");
        display_string(61,1, &winner.name); 
        display_string(86,1, "?"); 
        display_string(1,20, "BTN4:Y BTN1:N");
        display_update(); 

        while (1)
        {    
            if (btn4() == 1)
            {
                update_score(rank);
            }
            else if (btn1() == 1)
            {
                delay(500);
                set_initials();
            }
        }
}


/** Called after a game has ended*/
void check_score(){
    int rank;
    for(rank = 0; rank < 10; rank++){
        if (winner.score >= highscore_list[rank].score)
        {
            set_initials(rank);
            break;
        }
    }
}

/* Update the highscore list*/
void update_score(int rank){
    
    strcpy(&highscore_list[rank].name, &winner.name);
}

void highscore_init(){
    /* Initialize highscore list */
    highscore_list[0].score = 0;
    strcpy(&highscore_list[0].name,"hi");
    highscore_list[1].score = 0;
    highscore_list[2].score = 0;
    highscore_list[3].score = 0;
    highscore_list[4].score = 0;
    highscore_list[5].score = 0;
    highscore_list[6].score = 0;
    highscore_list[7].score = 0;
    highscore_list[8].score = 0;
    highscore_list[9].score = 0;
}