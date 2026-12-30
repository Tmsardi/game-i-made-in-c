#include <stdio.h>
#include <ncurses.h>
#include "config.h"

void startMain(jugador Player)
{
    initscr();

    mapTable MapTable = ReadMap();
    ImportMap(MapTable);

    refresh();

    

    
    MainLoop(Player);

    getch();




    endwin();
}

void MainLoop(jugador Player)
{
    enemy pulpo = { 29, 20, 1, 1, 2, "P"};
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



        if(Collision(Player.y, Player.x) == 1)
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
    char Cenemy;

    for(int i = 0; i < EnemyTable.count; i++){
        if(fnaf%EnemyTable.coord[i].fnaf == 0)
        {

            mvprintw(EnemyTable.coord[i].y, EnemyTable.coord[i].x, " ");

            if(Player.x - EnemyTable.coord[i].x > 0)
                Cenemy = 'h';
            else if(Player.x - EnemyTable.coord[i].x < 0)
                Cenemy = 'l';
            if(Player.y - EnemyTable.coord[i].y > 0){
                if(Cenemy == 'h') 
                    Cenemy = 'u';
                else if(Cenemy == 'l')
                    Cenemy = 'i';
                else
                    Cenemy = 'k';
            }
            else if(Player.y - EnemyTable.coord[i].y < 0){
                if(Cenemy == 'h') 
                    Cenemy = 'b';
                else if(Cenemy == 'l')
                    Cenemy = 'n';
                else
                    Cenemy = 'j';

            }
            switch(Cenemy){
                case('h'):
                    EnemyTable.coord[i].x++;
                    break;
                case('l'):
                    EnemyTable.coord[i].x--;
                    break;
                case('k'):
                    EnemyTable.coord[i].y++;
                    break;
                case('j'):
                    EnemyTable.coord[i].y--;
                    break;


                case('u'):
                    EnemyTable.coord[i].x++;
                    EnemyTable.coord[i].y++;
                    break;
                case('i'):
                    EnemyTable.coord[i].x--;
                    EnemyTable.coord[i].y++;
                    break;
                case('b'):
                    EnemyTable.coord[i].x++;
                    EnemyTable.coord[i].y--;
                    break;
                case('n'):
                    EnemyTable.coord[i].x--;
                    EnemyTable.coord[i].y--;
                    break;




                }

        if(Collision(EnemyTable.coord[i].y, EnemyTable.coord[i].x) == 1)
        switch(Cenemy){
            case('k'):
                EnemyTable.coord[i].y--;
                break;
            case('j'):
                EnemyTable.coord[i].y++;
                break;
            case('l'):
                EnemyTable.coord[i].x++;
                break;
            case('h'):
                EnemyTable.coord[i].x--;
                break;


            case('u'):
                EnemyTable.coord[i].y--;
                EnemyTable.coord[i].x--;
                break;
             case('i'):
                EnemyTable.coord[i].y--;
                EnemyTable.coord[i].x++;
                break;
             case('b'):
                EnemyTable.coord[i].y++;
                EnemyTable.coord[i].x--;
                break;
             case('n'):
                EnemyTable.coord[i].y++;
                EnemyTable.coord[i].x++;
                break;
 


        }


        }


        mvprintw(EnemyTable.coord[i].y, EnemyTable.coord[i].x, EnemyTable.coord[i].ascii);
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

void rmEnemy(jugador Player)
{
    int i = encounter(Player);
    int remaining = EnemyTable.count - i - 1;

    if(EnemyTable.coord[i].x == Player.x &&
       EnemyTable.coord[i].y == Player.y){
        memmove(&EnemyTable.coord[i], &EnemyTable.coord[i + 1], remaining * sizeof(EnemyTable.coord[0]));
    
        EnemyTable.count--;
    }



}

int Collision(int y, int x)
{
    for (int i = 0; i < CollisionTablex.count; i++) {
        if (CollisionTablex.coord[i] == x &&
            CollisionTabley.coord[i] == y) {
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
mapTable ReadMap()
{

    FILE* Map;
    int ch;

    mapTable MapTable;

    Map = fopen("Map", "r");

    if(Map == NULL){
        fprintf(stderr, "Error cargando los mapas.");
        exit(1);
    }



    while ((ch = fgetc(Map)) != EOF)
        da_append(MapTable, ch);

    return MapTable;

    fclose(Map);
}

void ImportMap(mapTable MapTable)
{
    char* d = "\n";
    
    char* CurrentLine = strtok(MapTable.coord, d);

    for(int i = 0; i < 30; i++)
    {
        if(CurrentLine[0] == '/')
            CurrentLine = strtok(NULL, d);

        for(int j = 0; j < 85; j++)
        {
            mvprintw(i, j,"%c", CurrentLine[j]);
            if(CurrentLine[j] == '#') 
                NewCollision(i, j);
        }
        if((CurrentLine = strtok(NULL, d)) == NULL)
            goto finish;

    }
        finish:



    return;
}
