#include "calculator.h"
#include "../../middle/malloc/malloc.h"

bool error = false;

/*
 * @brief  计算表达式的值
 * @param  expression：表达式字符串
 * @param  resStr：结果字符串
 * @return 无
 */
int evaluate(char* expression, char* resStr) 
{
	error = false;
    if (!isExpressionValid(expression)) 
	{
        printf("Invalid expression\n");
        return 1;
    }

    Stack values;  // 操作数栈
    Stack ops;     // 运算符栈
    init(&values);
    init(&ops);

    int i;
    for (i = 0; i < strlen(expression); i++) {
        // 跳过空格
        if (isspace(expression[i]))
            continue;

        if (isdigit(expression[i]) || (expression[i] == '.')) {  // 处理操作数，包括小数
            double num = 0;
            int decimal = 0;
            double decimalPlace = 1;
            while (isdigit(expression[i]) || (expression[i] == '.')) {
                if (expression[i] == '.') {
                    decimal = 1;
                    i++;
                    continue;
                }
                if (decimal) {
                    decimalPlace *= 10;
                    num = num + ((double)(expression[i] - '0') / decimalPlace);
                }
                else {
                    num = num * 10 + (double)(expression[i] - '0');
                }
                i++;
            }
            i--;  // 回退一个位置
            push(&values, num);
        }
        // 处理负号（在开头或括号后）
        else if (expression[i] == '-' && (i == 0 || expression[i - 1] == '(') )
        {
                push(&values, 0);  // 先压入 0 作为被减数或被乘数
                push(&ops, '-');
        }
        else if (expression[i] == '(')
        {  // 处理左括号
            push(&ops, expression[i]);
        }
        else if (expression[i] == ')') 
        {  // 处理右括号
            while (!isEmpty(&ops) && peek(&ops) != '(') 
            {
                double b = pop(&values);
                double a = pop(&values);
                char op = (char)pop(&ops);
                double result = applyOp(a, b, op);
                push(&values, result);
            }
            pop(&ops);  // 弹出左括号
        }
        else
        {  // 处理运算符
            while (!isEmpty(&ops) && precedence(expression[i]) <= precedence(peek(&ops))) 
            {
                double b = pop(&values);
                double a = pop(&values);
                char op = (char)pop(&ops);
                double result = applyOp(a, b, op);
                push(&values, result);
            }
            push(&ops, expression[i]);
        }
    }

    while (!isEmpty(&ops)) 
    {
        double b = pop(&values);
        double a = pop(&values);
        char op = (char)pop(&ops);
        double result = applyOp(a, b, op);
        push(&values, result);
    }

    Nunber2String(pop(&values), resStr, 6);

    if(error || !isEmpty(&values))
        return 1;
    else
        return 0;
}

/*
 * @brief  检查表达式是否合法
 * @param  expression：表达式字符串
 * @return 无
 */
int isExpressionValid(char* expression)
{
    int len = strlen(expression);
    int numCount = 0;
    int opCount = 0;
    int parenCount = 0;

    for (int i = 0; i < len; i++) {
        if (isdigit(expression[i]) || (expression[i] == '.')) {  // 操作数
            while (isdigit(expression[i]) || (expression[i] == '.')) {
                i++;
            }
            numCount++;
            i--;
        }
        // 运算符
        else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/' || expression[i] == '^') 
        {  
            // 处理负号（在开头或括号后）
            if (expression[i] == '-' && (i != 0 || expression[i - 1] != '('))
            {
                opCount++;
            }
        }
        else if (expression[i] == '(') {  // 左括号
            parenCount++;
        }
        else if (expression[i] == ')') {  // 右括号
            parenCount--;
            if (parenCount < 0) {
                return 0;  // 右括号多于左括号，不合法
            }
        }
        else if (!isspace(expression[i])) {  // 其他非法字符
            return 0;
        }
    }

    if (parenCount != 0) {
        return 0;  // 左右括号数量不匹配，不合法
    }
    if (opCount >= numCount) {
        return 0;  // 运算符数量大于等于操作数数量，不合法
    }
    return 1;  // 合法表达式
}



/*-------------------------------------------
					栈
--------------------------------------------*/
/*
 * @brief  初始化栈
 * @param  s：栈指针
 * @return 无
 */
void init(Stack* s) 
{
    s->top = NULL;
}

/*
 * @brief  检查栈是否为空
 * @param  s：栈指针
 * @return 结果
 */
int isEmpty(Stack* s)
{
    return s->top == NULL;
}

/*
 * @brief  入栈操作
 * @param  s：栈指针
 * @param  value：入栈值
 * @return 无
 */
void push(Stack* s, double value) 
{
    Node* newNode = (Node*)mymalloc(sizeof(Node));
    if (newNode == NULL) 
	{
        printf("Memory allocation failed\n");
        error = false;
        return;
    }
    newNode->data = value;
    newNode->next = s->top;
    s->top = newNode;
}

/*
 * @brief  出栈操作
 * @param  s：栈指针
 * @return 出栈值
 */
double pop(Stack* s) 
{
    if (isEmpty(s)) 
	{
        printf("Stack Underflow\n");
        error = true;
        return 0;
    }
    Node* temp = s->top;
    double value = temp->data;
    s->top = s->top->next;
    myfree(temp);
    return value;
}

/*
 * @brief  获取栈顶元素
 * @param  s：栈指针
 * @return 栈顶元素
 */
double peek(Stack* s) 
{
    if (isEmpty(s)) 
	{
        printf("Stack is Empty\n");
        error = true;
        return 0;
    }
    return s->top->data;
}


/*-------------------------------------------
					运算符
--------------------------------------------*/
/*
 * @brief  获取运算符的优先级
 * @param  op：运算符
 * @return 结果
 */
int precedence(char op) 
{
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

/*
 * @brief  对两个数进行运算
 * @param  a, b：操作数
 * @param  op：运算符
 * @return 结果
 */
double applyOp(double a, double b, char op) 
{
    switch (op) {
    case '+':
        return a + b;
    case '-':
        return a - b;
    case '*':
        return a * b;
    case '/':
        if (fabs(b) < 1e-10) {  // 处理除数为 0 的情况，使用 fabs 避免浮点数精度问题
            printf("Division by zero is not allowed\n");
            error = true;
            return 0;
        }
        return a / b;
    case '^':
        return pow(a, b);  // 使用 pow 函数进行幂运算
    }
    return 0;
}




/*-------------------------------------------
					字符串处理
--------------------------------------------*/
/*
 * @brief  字符串转数字
 * @param  str：字符串
 * @return 结果
 */
double String2Number(const char* str) 
{
    double result = 0.0;
    int sign = 1;
    int i = 0;

    // 处理正负号
    if (str[i] == '-' || str[i] == '+') 
    {
        if (str[i] == '-') 
        {
            sign = -1;
        }
        i++;
    }

    // 处理整数部分
    while (str[i] >= '0' && str[i] <= '9') 
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }

    // 处理小数部分
    if (str[i] == '.') 
    {
        i++;
        double decimalFactor = 0.1;
        while (str[i] >= '0' && str[i] <= '9') 
        {
            result += (str[i] - '0') * decimalFactor;
            decimalFactor /= 10;
            i++;
        }
    }

    return result * sign;
}

/*
 * @brief  数字转字符串
 * @param  num：数字
 * @param  str：转换结果字符串
 * @param  precision：小数点位数
 * @return 无
 */
void Nunber2String(double num, char* str, int precision)
{
    // 分离整数部分和小数部分
    long long intPart = (long long)num;
    double decimalPart = num - (double)intPart;
    char intStr[64];// 足够存储最大的long long整数
    int i = 0;

    // 处理负数
    if (num < 0) {
        *str++ = '-';
        num = -num;
    }

    // 将整数部分转换为字符串
    if (intPart == 0) 
    {
        intStr[i++] = '0';
    }
    else 
    {
        while (intPart > 0) {
            intStr[i++] = intPart % 10 + '0';
            intPart /= 10;
        }
    }
    // 反转整数部分字符串
    for (int j = 0; j < i / 2; j++) {
        char temp = intStr[j];
        intStr[j] = intStr[i - 1 - j];
        intStr[i - 1 - j] = temp;
    }
    // 将整数部分复制到结果字符串
    for (int j = 0; j < i; j++) {
        *str++ = intStr[j];
    }

    // 处理小数部分
    if (precision > 0) 
    {
        *str++ = '.';
        for (int k = 0; k < precision; k++) {
            decimalPart *= 10;
            int digit = (int)decimalPart;
            *str++ = digit + '0';
            decimalPart -= (double)digit;
        }
    }
    *str = '\0';
}




//int main() {
//    //char expression[] = "-1-(3.5+(-2.1*(-4))-((8.2)/2)^2.5)";
//    char expression[] = "-1-(3.5+2)";
//    double result = evaluate(expression);
//    printf("The result of the expression is: %lf\n", result);
//    return 0;
//}







