#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "function.h"
//read the whole line and eat the line break
void ReadLine(char* buffer, int size) 
{
    fgets(buffer, size, stdin);

    if (buffer[0] == '\n')
        fgets(buffer, size, stdin);

    buffer[strcspn(buffer, "\n")] = '\0';
}
//judge whether the string is made up of digits
int IsDigits(const char* s) 
{
    if (strlen(s) == 0) return 0;
    for (int i = 0; s[i] != '\0'; i++)
        if (!isdigit((unsigned char)s[i]))
            return 0;
    return 1;
}
//input integers and check
int InputInt(const char* prompt) 
{
    char buf[50];
    while (1) 
    {
        printf("%s", prompt);
        ReadLine(buf, sizeof(buf));

        if (IsDigits(buf))
            return atoi(buf);

        printf("Invalid input! Digits only.\n");
    }
}
//check the number and lenth of phone number(lenth between 5-15)
void InputPhone(char* buffer, int size, const char* prompt)
{
    char buf[50];
    while (1) {
        printf("%s", prompt);
        ReadLine(buf, sizeof(buf));

        if (!IsDigits(buf)) 
        {
            printf("Phone number must be digits only.\n");
            continue;
        }
        if (strlen(buf) < 5 || strlen(buf) > 15) 
        {
            printf("Invalid phone number length.\n");
            continue;
        }

        strcpy(buffer, buf);
        return;
    }
}
