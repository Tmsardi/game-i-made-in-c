#include <stdio.h>
#include <ncurses.h>
#include "config.h"


void startPve(int vs, jugador Player, enemy enemigo)
{
    if (vs == 0)
        return;

    getEnt(vs);
    PveLoop(Player, enemigo);
    
    return;
}

void PveLoop(jugador Player, enemy enemigo)
{

    noecho();
    
    mvprintw(31, 85, "enemigo");
    mvprintw(34, 95, "Atacar: A");


    while(1)
    {
        int c = getch();

        switch(c){
            case('A'):
                printw("Decidiste atacar.");
                if(PveAttack(Player, enemigo) == 1)
                return;
            break;
        }
        

    
    }



    echo();
}


int PveAttack(jugador Player, enemy enemigo)
{
    enemigo.vida--;
    
    switch(enemigo.vida) 
        case(0):
            PveResult(1, Player);
            return 1;







}



int PveResult(int Result, jugador Player)
{


    switch(Result)
    {
        case(1):

            PveClean(Player);
            refresh();
            mvprintw(35, 100, "Haz Ganado");
            return 1;            
        break;

    }





}

void PveClean(jugador Player)
{

    for(int i = 0; i < 39; i++)
    {
        mvprintw(i, 85, "                                                                 ");
        rmEnemy(Player);

    }
    

}
