#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"
#include <time.h>

void initializeTypes(Type Types[18])
{

    FILE *file;
    file = fopen("types.txt", "r");
    if (file == NULL)
    {
        printf("File could not be opened\n");
        exit(1);
    }

    for (int i = 0; i < 18; i++)
    {
        if (fscanf(file, "%49s", Types[i].name) != 1)
        {
            printf("Error reading type name\n");
            fclose(file);
            exit(1);
        }
        for (int j = 0; j < 18; j++)
        {
            if (fscanf(file, "%49s %f", Types[i].effects[j].defName, &Types[i].effects[j].multiplier) != 2)
            {
                printf("Error reading type effect\n");
                fclose(file);
                exit(1);
            }
            strcpy(Types[i].effects[j].atkName, Types[i].name);
        }

        strcpy(Types[i].effects[18].atkName, Types[i].name);
        strcpy(Types[i].effects[18].defName, "None");
        Types[i].effects[18].multiplier = 1.0;
    }

    fclose(file);
}

void initializeMoves(Type Types[18], Move **movesOut, int *countOut)
{

    FILE *file;
    file = fopen("moves.txt", "r");
    if (file == NULL)
    {
        printf("File could not be opened\n");
        exit(1);
    }

    Move *Moves = NULL;
    int moveCount = 0;
    char line[200];
    while (fgets(line, sizeof(line), file) != NULL)
    {
        moveCount++;
    }

    Moves = malloc(moveCount * sizeof(Move));
    if (Moves == NULL)
    {
        printf("Memory could not be allocated\n");
        fclose(file);
        exit(1);
    }

    rewind(file);
    char typeName[50];
    char categoryName[50];
    float power;
    for (int i = 0; i < moveCount; i++)
    {
        if (fscanf(file, "%49s %49s %49s %f", Moves[i].name,
                   typeName, categoryName, &power) != 4)
        {
            printf("Error reading move\n");
            fclose(file);
            free(Moves);
            exit(1);
        }
        Moves[i].power = power;
        int found = 0;
        for (int j = 0; j < 18; j++)
        {
            if (strcmp(typeName, Types[j].name) == 0)
            {

                Moves[i].type = Types[j];
                found = 1;
                break;
            }
        }
        if (found == 0)
        {
            printf("Type not found\n");
            fclose(file);
            free(Moves);
            exit(1);
        }

        if (strcmp(categoryName, "Physical") == 0)
        {

            Moves[i].category = physicalAttack;
            Moves[i].range = 2;
        }
        else if (strcmp(categoryName, "Special") == 0)
        {
            Moves[i].category = specialAttack;
            Moves[i].range = 4;
        }
        else
        {
            printf("Invalid move category\n");
            fclose(file);
            free(Moves);
            exit(1);
        }
    }

    fclose(file);
    *movesOut = Moves;
    *countOut = moveCount;
}

void initializePokemons(Type Types[18], Move *Moves, int moveCount,
                        Pokemon **pokemonsOut, int *countOut)
{

    if (moveCount < 4)
    {
        printf("Not enough moves\n");
        free(Moves);
        exit(1);
    }

    FILE *file;
    file = fopen("pokemon.txt", "r");
    if (file == NULL)
    {
        printf("File could not be opened\n");
        free(Moves);
        exit(1);
    }
    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;
    char line[200];
    while (fgets(line, sizeof(line), file) != NULL)
    {
        pokemonCount++;
    }

    Pokemons = malloc(pokemonCount * sizeof(Pokemon));
    if (Pokemons == NULL)
    {
        printf("Memory could not be allocated\n");
        fclose(file);
        free(Moves);
        exit(1);
    }

    rewind(file);

    char type1Name[50];
    char type2Name[50];
    for (int i = 0; i < pokemonCount; i++)
    {
        if (fscanf(file, "%49s %49s %49s %d %d %d %d %d %d",
                   Pokemons[i].name, type1Name, type2Name,
                   &Pokemons[i].maxHP, &Pokemons[i].attack,
                   &Pokemons[i].defense, &Pokemons[i].spAtk,
                   &Pokemons[i].spDef, &Pokemons[i].speed) != 9)
        {
            printf("Error reading Pokemon\n");
            fclose(file);
            free(Pokemons);
            free(Moves);
            exit(1);
        }
        Pokemons[i].currentHP = Pokemons[i].maxHP;
        int found = 0;
        for (int j = 0; j < 18; j++)
        {
            if (strcmp(type1Name, Types[j].name) == 0)
            {
                Pokemons[i].types[0] = Types[j];
                found = 1;
                break;
            }
        }
        if (found == 0)
        {
            printf("First type not found\n");
            fclose(file);
            free(Pokemons);
            free(Moves);
            exit(1);
        }
        if (strcmp(type2Name, "-") == 0)
        {
            strcpy(Pokemons[i].types[1].name, "None");
            for (int j = 0; j < 18; j++)
            {
                strcpy(Pokemons[i].types[1].effects[j].atkName, "None");
                strcpy(Pokemons[i].types[1].effects[j].defName, Types[j].name);
                Pokemons[i].types[1].effects[j].multiplier = 1.0;
            }

            strcpy(Pokemons[i].types[1].effects[18].atkName, "None");
            strcpy(Pokemons[i].types[1].effects[18].defName, "None");
            Pokemons[i].types[1].effects[18].multiplier = 1.0;
        }
        else
        {
            int found2 = 0;

            for (int j = 0; j < 18; j++)
            {
                if (strcmp(type2Name, Types[j].name) == 0)
                {
                    Pokemons[i].types[1] = Types[j];
                    found2 = 1;
                    break;
                }
            }

            if (found2 == 0)
            {
                printf("Second type not found\n");
                fclose(file);
                free(Pokemons);
                free(Moves);
                exit(1);
            }
        }
        int selected[4];
        for (int k = 0; k < 4; k++)
        {
            int random = rand() % moveCount;
            int duplicate = 0;
            for (int j = 0; j < k; j++)
            {
                if (selected[j] == random)
                {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate == 1)
            {
                k--;
                continue;
            }
            selected[k] = random;
            Pokemons[i].moves[k] = Moves[random];
        }
    }

    fclose(file);
    *pokemonsOut = Pokemons;
    *countOut = pokemonCount;
}

void initialize(Type Types[18], Move **Moves, int *moveCount,
                Pokemon **Pokemons, int *pokemonCount,
                Player *Player1, Player *Player2)
{
    initializeTypes(Types);
    initializeMoves(Types, Moves, moveCount);
    initializePokemons(Types, *Moves, *moveCount, Pokemons, pokemonCount);
    strcpy(Player1->name, "Kiki");
    strcpy(Player2->name, "Jiji");

    if (*pokemonCount < 6)
    {
        printf("Not enough Pokemons\n");
        free(*Pokemons);
        free(*Moves);
        exit(1);
    }

    int selected[6];
    for (int i = 0; i < 6; i++)
    {
        int random = rand() % (*pokemonCount);
        int duplicate = 0;
        for (int j = 0; j < i; j++)
        {
            if (selected[j] == random)
            {
                duplicate = 1;
                break;
            }
        }
        if (duplicate == 1)
        {
            i--;
            continue;
        }

        selected[i] = random;
        Player1->Pokemons[i] = (*Pokemons)[random];
    }
    for (int i = 0; i < 6; i++)
    {
        int random = rand() % (*pokemonCount);
        int duplicate = 0;
        for (int j = 0; j < i; j++)
        {
            if (selected[j] == random)
            {
                duplicate = 1;
                break;
            }
        }
        if (duplicate == 1)
        {
            i--;
            continue;
        }

        selected[i] = random;
        Player2->Pokemons[i] = (*Pokemons)[random];
    }

    Player1->position.x = 0;
    Player1->position.y = 4;
    Player2->position.x = 9;
    Player2->position.y = 4;
    Player1->currentIndex = 1;
    Player2->currentIndex = 1;
}

void freeMemory(Move *Moves, Pokemon *Pokemons){

    free(Moves);
    free(Pokemons);

}

int main()
{

    Player Player1;
    Player Player2;
    srand(time(NULL));
    Type Types[18];
    Move *Moves = NULL;
    int moveCount = 0;
    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;
    initialize(Types, &Moves, &moveCount,&Pokemons, &pokemonCount, &Player1, &Player2);  
    game(&Player1, &Player2);
    freeMemory(Moves,Pokemons);
    return 0;
}
