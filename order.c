#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "order.h"
#include "drinks.h"
#include "customer.h"


static void EnsureHistoryCap(Customer* c)
{
    if (c->orderCount >= c->orderCap)
    {
        c->orderCap = (c->orderCap == 0) ? 4 : c->orderCap * 2;
        c->orderHistory = realloc(c->orderHistory, c->orderCap * sizeof(char*));
    }
}



double PlaceOrder(int idx)
{
    // display all the drinks
    for (int i = 0; i < drinkCount; i++)
        printf("%d. %s ($%.2f)\n", i, drinks[i].name, drinks[i].basePrice);

    int drinkChoice;
    printf("Select drink: ");
    scanf("%d", &drinkChoice);

    double price = drinks[drinkChoice].basePrice;

    // check the balance
    if (customers[idx].balance < price) {
        printf("\nBalance insufficient! You need $%.2f but only have $%.2f.\n",
            price, customers[idx].balance);
        printf("Please deposit money first.\n");
        return 0;
    }

    // customize the coffee (without extra charge)
    int beanChoice, milkChoice, tempChoice, sugarLevel;

    printf("\n--- Customization Options ---\n");

    // coffee bean
    printf("Select Bean Type:\n");
    printf("0. Arabica\n1. Robusta\n2. Blend\n");
    printf("Your choice: ");
    scanf("%d", &beanChoice);
    if (beanChoice < 0 || beanChoice > 2) beanChoice = 0; // in case a illegal input

    // milk
    printf("\nSelect Milk Type:\n");
    printf("0. Whole Milk\n1. Skim Milk\n2. Soy Milk\n3. Almond Milk\n");
    printf("Your choice: ");
    scanf("%d", &milkChoice);
    if (milkChoice < 0 || milkChoice > 3) milkChoice = 0;

    // choose hot or iced
    printf("\nTemperature (0=Hot, 1=Iced): ");
    scanf("%d", &tempChoice);
    if (tempChoice != 0 && tempChoice != 1) tempChoice = 0;

    // number of sugars(0-5)
    printf("\nSugar Level (0-5): ");
    scanf("%d", &sugarLevel);
    if (sugarLevel < 0) sugarLevel = 0;
    if (sugarLevel > 5) sugarLevel = 5;

    //deduct balance
    customers[idx].balance -= price;

    // record the order
    EnsureHistoryCap(&customers[idx]);

    // create the character string of order
    customers[idx].orderHistory[customers[idx].orderCount] = malloc(200);

    // bean/milk/temp 
    const char* beanText[] = { "Arabica", "Robusta", "Blend" };
    const char* milkText[] = { "Whole Milk", "Skim Milk", "Soy Milk", "Almond Milk" };
    const char* tempText[] = { "Hot", "Iced" };

    sprintf(customers[idx].orderHistory[customers[idx].orderCount],
        "Ordered %s | Bean: %s | Milk: %s | %s | Sugar: %d | Price: $%.2f\n",
        drinks[drinkChoice].name,
        beanText[beanChoice],
        milkText[milkChoice],
        tempText[tempChoice],
        sugarLevel,
        price
    );

    customers[idx].orderCount++;

    printf("\nOrder placed successfully! Total = $%.2f\n", price);
    return price;
}

