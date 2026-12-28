#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>


// mis archivos

#include "config.h"

#include "Gameplay.c"
#include "pve.c"
#include "Ent.c"

CollisionTable CollisionTablex;
CollisionTable CollisionTabley;
enemyTable EnemyTable;
int fnaf;



int main()
{
    
    

    jugador Player = {20, 20, 1};


    startMain(Player);



    return 0;
}


