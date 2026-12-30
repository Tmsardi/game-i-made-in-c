#ifndef CONFIG_H
#define CONFIG_H
// structs

    typedef struct{
        int x;
        int y;
        int vida;
    } jugador;

    typedef struct{
        int x;
        int y;
        int vida;
        int class;
        int fnaf;
        char* ascii;
    } enemy;

    typedef struct{
        int* coord;    
        size_t count;
        size_t capacity;
    } CollisionTable;


    typedef struct{
        enemy* coord;    
        size_t count;
        size_t capacity;
    } enemyTable;

    typedef struct{
        char* coord;    
        size_t count;
        size_t capacity;
    } mapTable;



// variables globales

    extern CollisionTable CollisionTablex;
    extern CollisionTable CollisionTabley;
    extern enemyTable EnemyTable;
    extern int fnaf;


// funciones propias

    #define da_append(xs,x)\
    do{ \
            if (xs.count >= xs.capacity){\
                if (xs.capacity == 0) xs.capacity = 256;\
                else xs.capacity *= 2;\
                xs.coord = realloc(xs.coord, xs.capacity*sizeof(*xs.coord));\
            }\
        xs.coord[xs.count++] = x;\
    } while(0)
 


// funciones de Gameplay.c

    void startMain(jugador Player);
    void MainLoop(jugador Player);


    int Collision(int y, int x);
    void NewCollision(int y, int x);
    void rmCollision(int y, int x);

    void NewEnemy(enemy enemigo);
    int encounter(jugador Player);
    void enemyLoop(jugador Player);
    void rmEnemy(jugador Player);
 
    mapTable ReadMap();
    void ImportMap(mapTable MapTable);


// funciones de pve.c

    void startPve(int vs, jugador Player, enemy enemigo);
    void PveLoop(jugador Player, enemy enemigo);
    int PveAttack(jugador Player, enemy enemigo);
    int PveResult(int Result, jugador Player);
    void PveClean(jugador Player);


// funciones de Ent.c

    enemy getEnt(int EntN);

#endif
