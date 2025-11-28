#define _CRT_SECURE_NO_WARNINGS 1
#ifndef DRINKS_H
#define DRINKS_H

typedef struct
{
    char name[30];
    double basePrice;
} Drink;

extern Drink* drinks;
extern int drinkCount;

void InitDrinks();
void FreeDrinks();
void AddDrink();
void EditDrinkPrice();

#endif
