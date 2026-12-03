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

int main()
{

    Type Types[18];
    initializeTypes(Types);
    
    return 0;
}
