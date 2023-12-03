/**
 * Functions related to displaying and storing highscores of players.
 * Modified by Chloe Wabingga, 2023-11-28
*/

#include "highscore.h"

/**
 * 
*/


/** Called after a game has ended*/
void check_score(){
    int rank;
    for(rank = 0; rank < 10; rank++){
        if (winner.score >= highscore_list[rank].score)
        {
            set_initials1();
            break;
        }
    }
}

/* Helper method to fix the bug in set_initials*/
void set_initials1(void){
    set_initials();
}

/**
 * BUG: Shows a random symbol next to the letters when scrolling through the alphabet
*/
void set_initials() {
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
                if (i == 25)
                {
                    i = -1;
                }
                
                display_clear_page(4);
                display_clear_page(3);
                i++;
                c = letter[i];
                delay(250);
            }
            
            /* Previous letter */
            if (btn3() == 1)
            {
                if (i == 0)
                {
                    i = 26;
                }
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
                update_score();
            }
            else if (btn1() == 1)
            {
                delay(500);
                set_initials();
            }
        } 
}

/* Update the highscore list*/
void update_score(int rank){
    display_clear();
    int i;
    for (i = 9; i >= rank; i--)
    {
        highscore_list[i].score = highscore_list[i-1].score;
        strcpy(&highscore_list[i-1].name,&highscore_list[i].name);
    } 

    strcpy(&highscore_list[rank].name, &winner.name);
    highscore_list[rank].score = winner.score;
    display_update();

    highscore_menu();
    
}

void highscore_init(){
    /* Initialize highscore list */
   /*  highscore_list[0].score = 0;
    highscore_list[1].score = 0;
    highscore_list[2].score = 0;
    highscore_list[3].score = 0;
    highscore_list[4].score = 0;
    highscore_list[5].score = 0;
    highscore_list[6].score = 0;
    highscore_list[7].score = 0;
    highscore_list[8].score = 0;
    highscore_list[9].score = 0; */

    winner.score = 11;
    highscore_list[0].score = 100;
    highscore_list[1].score = 8;
    highscore_list[2].score = 7;
    highscore_list[3].score = 6;
    highscore_list[4].score = 5;
    highscore_list[5].score = 4;
    highscore_list[6].score = 3;
    highscore_list[7].score = 2;
    highscore_list[8].score = 1;
    highscore_list[9].score = 0;
}

void highscore_menu(){
    int i = 0;
    while (1)
    {
        char score_str[100];
        char rank[1];

        /* Scroll*/
        if (btn2() == 1 && i < 9)
        {
            i++;
            delay(250);
        }
        if (btn3() == 1 && i > 0)
        {
            i--;
            delay(250);
        }

        display_clear();
        display_string(1,1,"Highscore");
        sprintf(rank,"%d",i+1);
        strncat(rank,":",1);
        display_string(73,1,rank);


        if (highscore_list[i].name == '\0')
        {
            display_string(1,12,"No highscore");
            display_update();
            
        } 
        else
        {
            display_string(1,12,&highscore_list[i].name);
            display_string(23,12,",");
            sprintf(score_str,"%d",highscore_list[i].score);
            display_string(30,12,score_str);
            display_update();
        }
        
        

    }
    
    
    


}