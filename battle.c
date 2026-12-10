#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void applyDamage(Player *attacker, Player *defender, Move *move)
{

    int atkIndex = attacker->currentIndex - 1;
    int defIndex = defender->currentIndex - 1;
    float attack, defense;
    int distance;
    distance = calculateDistance(attacker->position, defender->position);
    if (move->range < distance)
    {
        printf("%s is out of range! (distance %d, range %d)\n", move->name, distance, move->range);
        return;
    }
    else
    {
        if (move->category == physicalAttack)
        {
            attack = attacker->Pokemons[atkIndex].attack;
            defense = defender->Pokemons[defIndex].defense;
        }
        else
        {
            attack = attacker->Pokemons[atkIndex].spAtk;
            defense = defender->Pokemons[defIndex].spDef;
        }
    }

    float typeEffect1 = 1.0;
    float typeEffect2 = 1.0;
    for (int i = 0; i < 19; i++)
    {
        if (strcmp(move->type.effects[i].defName, defender->Pokemons[defIndex].types[0].name) == 0)
        {
            typeEffect1 = move->type.effects[i].multiplier;
        }
        if (strcmp(move->type.effects[i].defName, defender->Pokemons[defIndex].types[1].name) == 0)
        {
            typeEffect2 = move->type.effects[i].multiplier;
        }
    }
    float STAB = 1.0;
    if ((strcmp(move->type.name, attacker->Pokemons[atkIndex].types[0].name) == 0) ||
        (strcmp(move->type.name, attacker->Pokemons[atkIndex].types[1].name) == 0))
    {
        STAB = 1.5;
    }

    float damage;
    damage = move->power * (attack / defense) * typeEffect1 * typeEffect2 * STAB;
    defender->Pokemons[defIndex].currentHP -= (int)damage;
    if (defender->Pokemons[defIndex].currentHP < 0)
    {
        defender->Pokemons[defIndex].currentHP = 0;
    }
    printf("Remaining HP: %d\n", defender->Pokemons[defIndex].currentHP);
}

void playRound(Player *Player1, Player *Player2, RoundLog *log)
{
    printBoard(Player1, Player2);
    int choice1, choice2, move1, move2, change1, change2;
    Position target1, target2;
    int alive1 = 0, alive2 = 0;
    for (int i = 0; i < 6; i++)
    {
        if (Player1->Pokemons[i].currentHP > 0)
        {
            alive1++;
        }
        if (Player2->Pokemons[i].currentHP > 0)
        {
            alive2++;
        }
    }

    // Player1's Choice
    printf("\n%s's turn\n", Player1->name);
    printf("1. Attack\n");
    printf("2. Change Pokemon\n");
    printf("3. Move\n");
    printf("Enter your choice: ");
    scanf("%d", &choice1);
    while (choice1 < 1 || choice1 > 3 || (choice1 == 2 && alive1 <= 1))
    {
        printf("Invalid choice. Try again: ");
        scanf("%d", &choice1);
    }

    // Player2's Choice
    printf("\n%s's turn\n", Player2->name);
    printf("1. Attack\n");
    printf("2. Change Pokemon\n");
    printf("3. Move\n");
    printf("Enter your choice: ");
    scanf("%d", &choice2);
    while (choice2 < 1 || choice2 > 3 || (choice2 == 2 && alive2 <= 1))
    {
        printf("Invalid choice. Try again: ");
        scanf("%d", &choice2);
    }

    //-------------------------------------------------------------------

    // Player1's Choice
    if (choice1 == 1)
    {
        int index = Player1->currentIndex - 1;
        printf("Chooce an attack:\n");
        for (int i = 0; i < 4; i++)
        {
            printf("%d. %s ", i + 1,
                   Player1->Pokemons[index].moves[i].name);

            printf("Range: %d\n",
                   Player1->Pokemons[index].moves[i].range);
        }

        printf("Enter your attack choice: ");
        scanf("%d", &move1);

        while (move1 < 1 || move1 > 4)
        {
            printf("Invalid choice. Try again: ");
            scanf("%d", &move1);
        }
    }
    else if (choice1 == 2)
    {

        printf("Choouse a Pokemon: \n");
        for (int i = 0; i < 6; i++)
        {
            if(Player1->Pokemons[i].currentHP>0 && i!=Player1->currentIndex-1)
            {
                printf("Pokemon's information: %d %s %d\n", i + 1,
                       Player1->Pokemons[i].name, Player1->Pokemons[i].currentHP);
            }
        }

        printf("Enter your Pokemon choice: ");
        scanf("%d", &change1);
        while ((change1 < 1 || change1 > 6) || Player1->Pokemons[change1 - 1].currentHP <= 0 || change1 == Player1->currentIndex)
        {
            printf("Invalid choice. Try again: ");
            scanf("%d", &change1);
        }
    }
    else if (choice1 == 3)
    {
        printf("Enter target position (x y): ");
        scanf("%d %d", &target1.x, &target1.y);
        int distance = calculateDistance(Player1->position, target1);
        while ((target1.x < 0 || target1.x > 9) ||
               (target1.y < 0 || target1.y > 9) ||
               (distance > 3 || distance == 0) ||
               (target1.x == Player2->position.x &&
                target1.y == Player2->position.y))
        {

            printf("Invalid choice. Try again: ");
            scanf("%d %d", &target1.x, &target1.y);
            distance = calculateDistance(Player1->position, target1);
        }
    }

    // Player2's Choice
    if (choice2 == 1)
    {
        int index = Player2->currentIndex - 1;
        printf("Chooce an attack:\n");
        for (int i = 0; i < 4; i++)
        {
            printf("%d. %s ", i + 1,
                   Player2->Pokemons[index].moves[i].name);

            printf("Range: %d\n",
                   Player2->Pokemons[index].moves[i].range);
        }

        printf("Enter your attack choice: ");
        scanf("%d", &move2);

        while (move2 < 1 || move2 > 4)
        {
            printf("Invalid choice. Try again: ");
            scanf("%d", &move2);
        }
    }
    else if (choice2 == 2)
    {

        printf("Choouse a Pokemon: \n");
        for (int i = 0; i < 6; i++)
        {
            if(Player2->Pokemons[i].currentHP>0 && i!=Player2->currentIndex-1)
            {
                printf("Pokemon's information: %d %s %d\n", i + 1,
                       Player2->Pokemons[i].name, Player2->Pokemons[i].currentHP);
            }
        }

        printf("Enter your Pokemon choice: ");
        scanf("%d", &change2);
        while ((change2 < 1 || change2 > 6) ||
               Player2->Pokemons[change2 - 1].currentHP <= 0 ||
               change2 == Player2->currentIndex)
        {
            printf("Invalid choice. Try again: ");
            scanf("%d", &change2);
        }
    }
    else if (choice2 == 3)
    {
        printf("Enter target position (x y): ");
        scanf("%d %d", &target2.x, &target2.y);
        int distance = calculateDistance(Player2->position, target2);
        while ((target2.x < 0 || target2.x > 9) ||
               (target2.y < 0 || target2.y > 9) ||
               (distance > 3 || distance == 0) ||
               (target2.x == Player1->position.x &&
                target2.y == Player1->position.y))
        {

            printf("Invalid choice. Try again: ");
            scanf("%d %d", &target2.x, &target2.y);
            distance = calculateDistance(Player2->position, target2);
        }
    }

    if (choice1 == 2)
    {
        Player1->currentIndex = change1;
    }
    if (choice2 == 2)
    {
        Player2->currentIndex = change2;
    }

    if (choice1 == 3 && choice2 == 3)
    {
        if (Player1->Pokemons[Player1->currentIndex - 1].speed >=
            Player2->Pokemons[Player2->currentIndex - 1].speed)
        {
            Player1->position = target1;

            if (target2.x != Player1->position.x ||
                target2.y != Player1->position.y)
            {
                Player2->position = target2;
            }
        }
        else
        {
            Player2->position = target2;

            if (target1.x != Player2->position.x ||
                target1.y != Player2->position.y)
            {
                Player1->position = target1;
            }
        }
    }
    else if (choice1 == 3)
    {
        Player1->position = target1;
    }
    else if (choice2 == 3)
    {
        Player2->position = target2;
    }

    int index1 = Player1->currentIndex - 1;
    int index2 = Player2->currentIndex - 1;
    int oldHP1 = Player1->Pokemons[index1].currentHP;
    int oldHP2 = Player2->Pokemons[index2].currentHP;

    if (choice1 == 1 && choice2 == 1)
    {

        if (Player1->Pokemons[index1].speed >=
            Player2->Pokemons[index2].speed)
        {

            applyDamage(Player1, Player2, &Player1->Pokemons[index1].moves[move1 - 1]);

            if (Player2->Pokemons[index2].currentHP > 0)
            {
                applyDamage(Player2, Player1,
                            &Player2->Pokemons[index2].moves[move2 - 1]);
            }
        }

        else
        {
            applyDamage(Player2, Player1, &Player2->Pokemons[index2].moves[move2 - 1]);

            if (Player1->Pokemons[index1].currentHP > 0)
            {
                applyDamage(Player1, Player2,
                            &Player1->Pokemons[index1].moves[move1 - 1]);
            }
        }
    }
    else if (choice1 == 1)
    {
        applyDamage(Player1, Player2,
                    &Player1->Pokemons[index1].moves[move1 - 1]);
    }
    else if (choice2 == 1)
    {
        applyDamage(Player2, Player1,
                    &Player2->Pokemons[index2].moves[move2 - 1]);
    }

    if (Player1->Pokemons[index1].currentHP == 0)
    {
        for (int i = 0; i < 6; i++)
        {
            if (Player1->Pokemons[i].currentHP > 0)
            {
                Player1->currentIndex = i + 1;
                break;
            }
        }
    }

    if (Player2->Pokemons[index2].currentHP == 0)
    {
        for (int i = 0; i < 6; i++)
        {
            if (Player2->Pokemons[i].currentHP > 0)
            {
                Player2->currentIndex = i + 1;
                break;
            }
        }
    }

    int damage1 = oldHP2 - Player2->Pokemons[index2].currentHP;
    int damage2 = oldHP1 - Player1->Pokemons[index1].currentHP;

    strcpy(log->summary, Player1->name);
    if (choice1 == 1)
    {
        sprintf(log->summary + strlen(log->summary),
                " chose %s (%d damage)",
                Player1->Pokemons[index1].moves[move1 - 1].name,
                damage1);
    }
    else if (choice1 == 2)
    {
        sprintf(log->summary + strlen(log->summary),
                " changed Pokemon to %s",
                Player1->Pokemons[index1].name);
    }
    else if (choice1 == 3)
    {
        sprintf(log->summary + strlen(log->summary),
                " position after move: (%d,%d)",
                Player1->position.x,
                Player1->position.y);
    }

    //----------------------------------------

    strcpy(log->summary + strlen(log->summary), " - ");
    strcpy(log->summary + strlen(log->summary), Player2->name);

    if (choice2 == 1)
    {
        sprintf(log->summary + strlen(log->summary),
                " chose %s (%d damage)",
                Player2->Pokemons[index2].moves[move2 - 1].name,
                damage2);
    }
    else if (choice2 == 2)
    {
        sprintf(log->summary + strlen(log->summary),
                " changed Pokemon to %s",
                Player2->Pokemons[index2].name);
    }
    else if (choice2 == 3)
    {
        sprintf(log->summary + strlen(log->summary),
                " position after move: (%d,%d)",
                Player2->position.x,
                Player2->position.y);
    }
}

void game(Player *Player1, Player *Player2)
{
    RoundLog *history = NULL;
    int roundCount = 0;
    int alive1 = 6, alive2 = 6;

    while (alive1 > 0 && alive2 > 0)
    {
        RoundLog *temp = realloc(history, (roundCount + 1) * sizeof(RoundLog));
        if (temp == NULL)
        {
            printf("Memory could not be allocated\n");
            free(history);
            return;
        }
        else
        {
            history = temp;
        }
        history[roundCount].roundNumber = roundCount + 1;
        playRound(Player1, Player2, &history[roundCount]);
        roundCount++;
        alive1 = 0, alive2 = 0;
        for (int i = 0; i < 6; i++)
        {
            if (Player1->Pokemons[i].currentHP > 0)
            {
                alive1++;
            }
            if (Player2->Pokemons[i].currentHP > 0)
            {
                alive2++;
            }
        }
    }

    if (alive1 == 0)
    {
        printf("Winner: %s\n", Player2->name);
    }
    else
    {
        printf("Winner: %s\n", Player1->name);
    }

    for (int i = 0; i < roundCount; i++)
    {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }
    free(history);
}
