#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "drinks.h"
#include "customer.h"
#include "order.h"
#include "function.h"




//claim for the function to read and save data
void LoadSystem();
void SaveSystem();
//initialize the whole system(as soon as the project begins)
void InitSystem()
{
	LoadSystem();
}
//free the memory
void FreeSystem()
{
	SaveSystem();
	FreeDrinks();
	FreeCustomers();
}




//display the main menu(choose manager or customer or exit)
void ShowMainMenu()
{
	int input;
	while (1)
	{
		printf("\n====== Welcome To Our Coffee Shop ======\n");
		printf("1. Manager\n");
		printf("2. Customer\n");
		printf("0. Exit\n ");
		scanf("%d", &input);
		switch (input)
		{
		case 1:
			ManagerMenu();
			break;
		case 2:
			CustomerMenu();
			break;
		case 0:
			return;
		default:
			printf("Invalid.\n");
		}
	}
}

//check whether the password is correct
int CheckManagerPassword()
{
	char pw[20];
	printf("Please Enter Your Password: ");
	scanf("%s", pw);
	return strcmp(pw, "coffee123");//the manager's password is "coffee123"(very important)
	//look at here
	//look at here
	//look at here
}
//edit information of drinks and customers
void ManagerMenu()
{
	int ret = CheckManagerPassword();
	if (ret != 0)
	{
		printf("Wrong password.\n");
		return;
	}
	int input;
	while (1)
	{
		printf("\n=== Manager Menu ===\n");
		printf("1. Add Drink\n");
		printf("2. Edit Drink Price\n");
		printf("3. Add Customer\n");
		printf("4. Edit Customer\n");
		printf("0. Back\n> ");
		scanf("%d", &input);

		switch (input)
		{
		case 1:
			AddDrink();
			break;
		case 2:
			EditDrinkPrice();
			break;
		case 3:
			AddCustomer();
			break;
		case 4:
			EditCustomerInfo();
			break;
		case 0:
			return;
		}
	}
}

//input ID and password and check
int CustomerLogin() 
{
	int id = InputInt("Enter ID: ");

	int idx = FindCustomerById(id);
	if (idx == -1) {
		printf("Customer not found.\n");
		return -1;
	}

	char pw[20];
	printf("Password: ");
	ReadLine(pw, 20);

	if (strcmp(pw, customers[idx].password) == 0)
		return idx;

	printf("Wrong password!\n");
	return -1;
}


//customer menu:order,deposit money and show order history
void CustomerMenu()
{
	int ret = CustomerLogin();
	if (ret == -1)
	{
		return;
	}
	int input;
	while (1)
	{
		printf("\n=== Customer Menu ===\n");
		printf("Balance: $%.2f\n", GetCustomerBalance(ret));
		printf("1. Place Order\n");
		printf("2. Deposit Money\n");
		printf("3. Show History\n");
		printf("0. Back\n> ");
		scanf("%d", &input);

		switch (input)
		{
		case 1:
			PlaceOrder(ret);
			break;
		case 2:
			DepositMoney(ret);
			break;
		case 3:
			ShowOrderHistory(ret);
			break;
		case 0:
			return;
		}
	}
}
//write the data into files(memory it)
void SaveSystem()
{
	FILE* df = fopen("data_drinks.txt", "w");
	fprintf(df, "%d\n", drinkCount);
	for (int i = 0; i < drinkCount; i++)
	{
		fprintf(df, "%s %lf\n", drinks[i].name, drinks[i].basePrice);
	}
	fclose(df);

	FILE* cf = fopen("data_customers.txt", "w");
	fprintf(cf, "%d\n", customerCount);
	for (int i = 0; i < customerCount; i++)
	{
		Customer* c = &customers[i];
		fprintf(cf, "%d %s %s %lf %d %s\n",
			c->id, c->name, c->phone, c->balance, c->orderCount, c->password);

		for (int j = 0; j < c->orderCount; j++)
			fprintf(cf, "%s", c->orderHistory[j]);
	}
	fclose(cf);
}
//read the data from files
void LoadSystem()
{
	FILE* df = fopen("data_drinks.txt", "r");
	if (df)
	{
		fscanf(df, "%d", &drinkCount);
		drinks = malloc(sizeof(Drink) * drinkCount);
		for (int i = 0; i < drinkCount; i++)
			fscanf(df, "%s %lf", drinks[i].name, &drinks[i].basePrice);
		fclose(df);
	}
	else
	{
		//in case that file dose not exist
		InitDrinks();
	}

	FILE* cf = fopen("data_customers.txt", "r");
	if (cf)
	{
		fscanf(cf, "%d", &customerCount);
		customers = malloc(sizeof(Customer) * customerCount);

		for (int i = 0; i < customerCount; i++)
		{
			Customer* c = &customers[i];
			fscanf(cf, "%d %s %s %lf %d %s",
				&c->id, c->name, c->phone, &c->balance, &c->orderCount, c->password);

			c->orderCap = c->orderCount;
			c->orderHistory = malloc(sizeof(char*) * c->orderCap);

			char buffer[200];
			fgets(buffer, 200, cf);
			for (int j = 0; j < c->orderCount; j++)
			{
				fgets(buffer, 200, cf);
				c->orderHistory[j] = malloc(200);
				strcpy(c->orderHistory[j], buffer);
			}
		}
		fclose(cf);
	}
	else
	{
		//in case files about customer do not exist
		InitCustomers();
	}
}
