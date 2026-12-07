#include <stdio.h>
#include <stdlib.h>
#include "pokemon.h"

int calculateDistance(Position p1, Position p2)
{
    int distance;
    distance = abs(p1.x - p2.x) + abs(p1.y - p2.y);
    return distance;
}

void printBoard(Player *Player1, Player *Player2)
{
    printf("  ");

    for (int i = 0; i < 10; i++)
    {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < 10; i++)
    {
        printf("%d ", i);
        for (int j = 0; j < 10; j++)
        {
            if (Player1->position.x == j && Player1->position.y == i)
            {
                printf("1 ");
            }
            else if (Player2->position.x == j && Player2->position.y == i)
            {
                printf("2 ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }

    printf("%s: %s\n", Player1->name,
           Player1->Pokemons[Player1->currentIndex - 1].name);

    printf("HP: %d/%d\n",
           Player1->Pokemons[Player1->currentIndex - 1].currentHP,
           Player1->Pokemons[Player1->currentIndex - 1].maxHP);

    printf("Position: (%d,%d)\n",
           Player1->position.x,
           Player1->position.y);

    printf("%s: %s\n", Player2->name,
           Player2->Pokemons[Player2->currentIndex - 1].name);

    printf("HP: %d/%d\n",
           Player2->Pokemons[Player2->currentIndex - 1].currentHP,
           Player2->Pokemons[Player2->currentIndex - 1].maxHP);

    printf("Position: (%d,%d)\n",
           Player2->position.x,
           Player2->position.y);

    int distance = calculateDistance(Player1->position, Player2->position);
    printf("Distance: %d\n", distance);
}