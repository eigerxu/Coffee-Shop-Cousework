#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include "drinks.h"
#include <string.h>
#include "function.h"
//arrays to store drinks
Drink* drinks = NULL;
int drinkCount = 0;
int drinkCap = 0;
//expand the capacity
static void EnsureDrinkCap()
{
    if (drinkCount >= drinkCap)
    {
        drinkCap = (drinkCap == 0) ? 4 : drinkCap * 2;
        drinks = realloc(drinks, drinkCap * sizeof(Drink));
    }
}

//initialize three kinds of initial drinks
void InitDrinks()
{
    drinks = malloc(3 * sizeof(Drink));
    drinkCap = 3;
    drinkCount = 3;

    strcpy(drinks[0].name, "Latte");
    drinks[0].basePrice = 4.0;

    strcpy(drinks[1].name, "Americano");
    drinks[1].basePrice = 3.0;

    strcpy(drinks[2].name, "Mocha");
    drinks[2].basePrice = 5.0;
}
//free the drinks array
void FreeDrinks()
{
    free(drinks);
}
//add new drinks
void AddDrink() 
{
    EnsureDrinkCap();
    printf("Drink name: ");
    ReadLine(drinks[drinkCount].name, 30);
    printf("Price: ");
    scanf("%lf", &drinks[drinkCount].basePrice);
    drinkCount++;
}
//add dinks price
void EditDrinkPrice()
{
    for (int i = 0; i < drinkCount; i++)
        printf("%d. %s ($%.2f)\n", i, drinks[i].name, drinks[i].basePrice);

    int ret;
    printf("Select: ");
    scanf("%d", &ret);

    printf("New price: ");
    scanf("%lf", &drinks[ret].basePrice);
}
