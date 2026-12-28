#include <stdio.h>
#include <ncurses.h>
#include "config.h"

void startMain(jugador Player)
{
    initscr();




    printw("####################################################################################");
    mvprintw(30, 0, "#####################################################################################");

    for(int i = 0; i < 30; i++)
    {
        mvprintw(i, 0, "#");
        mvprintw(i, 84, "#");
        NewCollision(i, 0);
        NewCollision(i, 84);

    }
    for(int i = 0; i < 150; i++){
        NewCollision(0, i);
        NewCollision(30, i);


    }
     // el maximo es maximo 30 150



     // el otro maximo es maximo 39 150

    refresh();

    

    
    MainLoop(Player);

    getch();




    endwin();
}

void MainLoop(jugador Player)
{
    enemy pulpo = { 29, 20, 1, 1, 2};
    NewEnemy(pulpo);

    while(1)
    {

        noecho();



        mvprintw(Player.y, Player.x, "@");
        
 

        int c = getch();
    

        switch(c){
        
            case('j'): 
                mvprintw(Player.y, Player.x, " ");
                Player.y++;
                break; 
            case('k'):
                mvprintw(Player.y, Player.x, " ");
                Player.y--;
                break; 
            case('h'):
                mvprintw(Player.y, Player.x, " "); 
                Player.x--;
                break; 
            case('l'):
                mvprintw(Player.y, Player.x, " ");
                Player.x++;
                break; 
        }



        if(Collision(Player) == 1)
        switch(c){
        
                case('k'): 
                Player.y++;
                break; 
            case('j'):
                Player.y--;
                break; 
            case('l'):
                Player.x--;
                break; 
            case('h'):
                Player.x++;
                break; 
        }

         enemyLoop(Player);

        if(encounter(Player) > -1)
            startPve(EnemyTable.coord[encounter(Player)].class, Player, EnemyTable.coord[encounter(Player)]);
        

    }

    
        

        echo();
}

void enemyLoop(jugador Player)
{
    fnaf++;

    for(int i = 0; i < EnemyTable.count; i++){
        if(fnaf%EnemyTable.coord[i].fnaf == 0)
        {
            if(Player.x - EnemyTable.coord[i].x > 0){
                mvprintw(EnemyTable.coord[i].y, EnemyTable.coord[i].x, " ");
                EnemyTable.coord[i].x++;
            } 
            else if(Player.x - EnemyTable.coord[i].x < 0){
                mvprintw(EnemyTable.coord[i].y, EnemyTable.coord[i].x, " ");
                EnemyTable.coord[i].x--;

            }
            if(Player.y - EnemyTable.coord[i].y > 0){
                mvprintw(EnemyTable.coord[i].y, EnemyTable.coord[i].x, " ");
                EnemyTable.coord[i].y++;

            } 
            
            else if(Player.y - EnemyTable.coord[i].y < 0){
                mvprintw(EnemyTable.coord[i].y, EnemyTable.coord[i].x, " ");
                EnemyTable.coord[i].y--;
            }
        }
        
    
        mvprintw(EnemyTable.coord[i].y, EnemyTable.coord[i].x, "?");
         
    }



    return;
}

void NewEnemy(enemy enemigo){
    da_append(EnemyTable, enemigo); 
}

int encounter(jugador Player)
{
    for(int i = 0; i < EnemyTable.count; i++){
        if(EnemyTable.coord[i].x == Player.x &&
           EnemyTable.coord[i].y == Player.y) {
            return i;       
        }


    }


    return -1;

}






int Collision(jugador Player)
{
    for (int i = 0; i < CollisionTablex.count; i++) {
        if (CollisionTablex.coord[i] == Player.x &&
            CollisionTabley.coord[i] == Player.y) {
            return 1;
        }
    }

    return 0;
}

void NewCollision(int y, int x)
{
    da_append(CollisionTablex, x);
    da_append(CollisionTabley, y);

}

void rmCollision(int y, int x)
{
    int count = CollisionTablex.count;

    for (int i = 0; i < count; i++) {
        if (CollisionTablex.coord[i] == x &&
            CollisionTabley.coord[i] == y) {

            int remaining = count - i - 1;

            if (remaining > 0) {
                memmove(&CollisionTablex.coord[i],
                        &CollisionTablex.coord[i + 1],
                        remaining * sizeof CollisionTablex.coord[0]);

                memmove(&CollisionTabley.coord[i],
                        &CollisionTabley.coord[i + 1],
                        remaining * sizeof CollisionTabley.coord[0]);
            }

            CollisionTablex.count--;
            CollisionTabley.count--;
            return;
        }
    }
}
