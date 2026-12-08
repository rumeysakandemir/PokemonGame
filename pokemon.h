#ifndef POKEMON_H
#define POKEMON_H

typedef struct TypeEffect{

    char atkName[50];
    char defName[50];
    float multiplier;
}TypeEffect;

typedef struct Type{

    char name[50];
    TypeEffect effects[19];
}Type;

typedef enum{

    specialAttack, 
    physicalAttack
}Category;


typedef struct Move{

    char name[50];
    Type type;
    Category category;
    float power;
    int range;
}Move;

typedef struct Position{

    int x;
    int y;
}Position;

typedef struct Pokemon
{

    char name[50];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
    
}Pokemon;

typedef struct Player
{
   
    char name[50];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
}Player;

typedef struct RoundLog
{
    
    int roundNumber;
    char summary[200];
}RoundLog;

int calculateDistance(Position p1, Position p2);
void printBoard(Player *Player1, Player *Player2);
void applyDamage(Player *attacker, Player *defender, Move *move);
void playRound(Player *Player1, Player *Player2, RoundLog *log);
void game(Player *Player1, Player *Player2);
void freeMemory(Move *Moves, Pokemon *Pokemons);

#endif 