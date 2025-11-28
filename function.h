#define _CRT_SECURE_NO_WARNINGS 1
#ifndef UTILS_H
#define UTILS_H

void ReadLine(char* buffer, int size);

int IsDigits(const char* s);
int InputInt(const char* prompt);
void InputPhone(char* buffer, int size, const char* prompt);

#endif
