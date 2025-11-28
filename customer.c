#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "customer.h"
#include "function.h"

//pointer to save all the customers
Customer* customers = NULL;
//current number of customer 
int customerCount = 0;
//current capacity of arrays
int customerCap = 0;
//function to expand capacity automatically
static void EnsureCustomerCap()
{
    if (customerCount >= customerCap)
    {
        customerCap = (customerCap == 0) ? 4 : customerCap * 2;
        customers = realloc(customers, customerCap * sizeof(Customer));
    }
}
//initialize the system of customers
void InitCustomers()
{
    customers = NULL;
    customerCap = 0;
    customerCount = 0;
}

//free all the dynamic memory about customer
void FreeCustomers()
{
    for (int i = 0; i < customerCount; i++)
    {
        //need to be freed point by point
        for (int j = 0; j < customers[i].orderCount; j++)
        {
            free(customers[i].orderHistory[j]);
        }
        free(customers[i].orderHistory);
    }
    free(customers);
}

//search customer by ID , if find ,return index value ,else return -1
int FindCustomerById(int id)
{
    for (int i = 0; i < customerCount; i++)
    {
        if (customers[i].id == id)
            return i;
    }
    return -1;
}
//get balance
double GetCustomerBalance(int ret)
{
    return customers[ret].balance;
}
//add new customer
void AddCustomer() 
{
    EnsureCustomerCap();
    Customer* c = &customers[customerCount];
    //enter basic information of customers
    c->id =InputInt("ID: ");
    printf("Name: ");
    ReadLine(c->name, 50);
    //function to check phone number
    InputPhone(c->phone, 20, "Phone: ");
    printf("Set Password: ");
    ReadLine(c->password, 20);
    //initialize the order information
    c->balance = 0;
    c->orderHistory = NULL;
    c->orderCount = 0;
    c->orderCap = 0;

    customerCount++;
}

//edit customer information
void EditCustomerInfo() 
{
    int id = InputInt("Enter ID: ");
    int idx = FindCustomerById(id);

    if (idx == -1) 
    {
        printf("Customer not found.\n");
        return;
    }
    //edit name
    printf("New name: ");
    ReadLine(customers[idx].name, 50);
    //edit phone number and check
    InputPhone(customers[idx].phone, 20, "New phone: ");
    //edit password
    printf("New password: ");
    ReadLine(customers[idx].password, 20);

    printf("Customer updated.\n");
}


//deposit money for account
void DepositMoney(int ret)
{
    double tmp;
    printf("Amount: ");
    scanf("%lf", &tmp);
    customers[ret].balance += tmp;
}

//show all the order history
void ShowOrderHistory(int ret)
{
    for (int i = 0; i < customers[ret].orderCount; i++)
        printf("%s", customers[ret].orderHistory[i]);
}
