/**
 * Functions related to displaying and storing highscores of players.
 * Modified by Chloe Wabingga, 2023-11-28
*/

#include "highscore.h"

static char letter[26] = { "ABCDEFGHIJKLMNOPQRSTUVWXYZ" };


/**
 * BUG: Allows scrolling further beyond A and Z
*/
void set_initials() {
    display_clear();
    display_update();
    
    display_string(1,1, "Initials:");
    display_line(79,83,9); 
    display_line(86,90,9);
    display_line(93,97,9);  
    display_update();

    int i = 0;
    int j = 0;
    int x = 70;

    while (x != 85)
        {
            char c = letter[i];
            char init = highscorename[j][1] = c;   
            display_update();

            /* Next letter */
            if ((PORTD >> 5) & 0b1 == 1)
            {
                display_clear_page(4);
                display_clear_page(3);
                i++;
                display_string(1,20,&c);
                display_update();
                quicksleep(2000000);
            }
            
            /* Previous letter */
            if ((PORTD >> 6) & 0b1 == 1)
            {
                display_clear_page(4);
                display_clear_page(3);
                i--;
                display_string(1,20,&c);
                display_update();
                quicksleep(2000000);
            }

            /* Confirm */
            if ((PORTD >> 7) & 0b1 == 1)
            {
                highscorename[j][1] = (int)&c;
                j++;
                x = x + 7;
                display_string(x,1,&c);
                display_update();
                quicksleep(5000000);
            }

        }


}