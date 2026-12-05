#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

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

int main()
{

    Type Types[18];
    Move *Moves = NULL;
    int moveCount = 0;
    initializeTypes(Types);
    initializeMoves(Types, &Moves, &moveCount);


    free(Moves);
    return 0;
}
