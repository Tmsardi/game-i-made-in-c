#include <stdio.h>
#include <ncurses.h>
#include "config.h"

enemy getEnt(int EntN)
{
    switch(EntN)
    {


        case(1):
               mvprintw(0, 86, "                         .                                       ");
               mvprintw(1, 86, "                       .- -.                                     "); 
               mvprintw(2, 86, "                      |     |                                    "); 
               mvprintw(3, 86, "                      | 0 0 |                                    "); 
               mvprintw(4, 86, "                      |     |                                    "); 
               mvprintw(5, 86, "                      (_____)                                    "); 
               mvprintw(6, 86, "                       |||||                                     "); 
               mvprintw(7, 86, "                      -+++++-                                    "); 
               mvprintw(8, 86, "                       0   0                                     "); 
               mvprintw(9, 86, "                    0    0    0                                  "); 
              mvprintw(10, 86, "                      0     0                                    "); 
              mvprintw(11, 86, "                   0   0  0   0                                  "); 
              mvprintw(12, 86, "                    0         0                                  "); 
              mvprintw(13, 86, "                     0       0                                   "); 
              mvprintw(14, 86, "                                                                 "); 
              mvprintw(15, 86, "                                                                 "); 
              mvprintw(16, 86, "                                                                 "); 
              mvprintw(17, 86, "                                                                 "); 
              mvprintw(18, 86, "                                                                 "); 
              mvprintw(19, 86, "                                                                 "); 
              mvprintw(20, 86, "                                                                 "); 
              mvprintw(21, 86, "                                                                 "); 
              mvprintw(22, 86, "                                                                 "); 
              mvprintw(23, 86, "                                                                 "); 
              mvprintw(24, 86, "                                                                 "); 
              mvprintw(25, 86, "                                                                 "); 
              mvprintw(26, 86, "                                                                 "); 
              mvprintw(27, 86, "                                                                 "); 
              mvprintw(28, 86, "                                                                 "); 
              mvprintw(29, 86, "                                                                 "); 
              mvprintw(30, 86, "                                                                 "); 

            enemy pulpo = {29, 20, 1};            
            return pulpo;



    }



}
