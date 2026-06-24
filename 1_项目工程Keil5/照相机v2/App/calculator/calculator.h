#ifndef __TOOL_CALCULATOR_H
#define __TOOL_CALCULATOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>

// 定义链栈节点结构体
typedef struct Node {
    double data;
    struct Node* next;
} Node;

// 定义栈结构体
typedef struct {
    Node* top;
} Stack;


int evaluate(char* expression, char* resStr);
int isExpressionValid(char* expression);

void init(Stack* s);
int isEmpty(Stack* s);
void push(Stack* s, double value) ;
double pop(Stack* s) ;
double peek(Stack* s);

int precedence(char op) ;
double applyOp(double a, double b, char op);

double String2Number(const char* str);
void Nunber2String(double num, char* str, int precision);



#endif
