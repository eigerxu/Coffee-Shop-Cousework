#define _CRT_SECURE_NO_WARNINGS 1
#ifndef CUSTOMER_H
#define CUSTOMER_H

typedef struct {
    char name[50];
    char phone[20];
    int id;
    double balance;
    char password[20];
    char** orderHistory;
    int orderCount;
    int orderCap;
} Customer;

extern Customer* customers;
extern int customerCount;

void InitCustomers();
void FreeCustomers();
int FindCustomerById(int id);
double GetCustomerBalance(int ret);
void AddCustomer();
void EditCustomerInfo();
void DepositMoney(int ret);
void ShowOrderHistory(int ret);

#endif
