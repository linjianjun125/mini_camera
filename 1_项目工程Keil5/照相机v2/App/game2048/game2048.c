#include "game2048.h"

#include "../../devices/rng/rng.h"



// 初始化游戏棋盘
void initBoard(int board[SIZE][SIZE]) 
{
    for (int i = 0; i < SIZE; i++) 
    {
        for (int j = 0; j < SIZE; j++) 
        {
            board[i][j] = 0;
        }
    }
    // 随机生成两个初始数字
    int count = 0;
    while (count < 2) 
    {
        int row = rng_get_random_num() % SIZE;
        int col = rng_get_random_num() % SIZE;
        if (board[row][col] == 0) 
        {
            board[row][col] = (rng_get_random_num() % 10 == 0) ? 4 : 2;
            count++;
        }
    }
}



// 检查是否可以移动
int canMove(int board[SIZE][SIZE]) 
{
    for (int i = 0; i < SIZE; i++) 
    {
        for (int j = 0; j < SIZE; j++) 
        {
            if (board[i][j] == 0) {
                return 1;
            }
            if (i < SIZE - 1 && board[i][j] == board[i + 1][j]) {
                return 1;
            }
            if (j < SIZE - 1 && board[i][j] == board[i][j + 1]) {
                return 1;
            }
        }
    }
    return 0;
}

// 合并一行
void mergeRow(int row[SIZE]) 
{
    int newRow[SIZE] = { 0 };
    int index = 0;
    for (int i = 0; i < SIZE; i++) 
    {
        if (row[i] != 0) {
            newRow[index++] = row[i];
        }
    }
    for (int i = 0; i < SIZE - 1; i++) 
    {
        if (newRow[i] == newRow[i + 1]) 
        {
            newRow[i] *= 2;
            newRow[i + 1] = 0;
            for (int j = i + 1; j < SIZE - 1; j++) {
                newRow[j] = newRow[j + 1];
            }
            newRow[SIZE - 1] = 0;
        }
    }
    for (int i = 0; i < SIZE; i++) {
        row[i] = newRow[i];
    }
}

// 向左移动
int moveLeft(int board[SIZE][SIZE])
{
    int moved = 0;
    for (int i = 0; i < SIZE; i++) 
    {
        int temp[SIZE];
        for (int j = 0; j < SIZE; j++) {
            temp[j] = board[i][j];
        }
        mergeRow(temp);
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] != temp[j]) {
                moved = 1;
                break;
            }
        }
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = temp[j];
        }
    }
    return moved;
}

// 向右移动
int moveRight(int board[SIZE][SIZE]) 
{
    int moved = 0;
    for (int i = 0; i < SIZE; i++) {
        int temp[SIZE];
        for (int j = 0; j < SIZE; j++) {
            temp[j] = board[i][SIZE - 1 - j];
        }
        mergeRow(temp);
        for (int j = 0; j < SIZE; j++) {
            if (board[i][SIZE - 1 - j] != temp[j]) {
                moved = 1;
                break;
            }
        }
        for (int j = 0; j < SIZE; j++) {
            board[i][SIZE - 1 - j] = temp[j];
        }
    }
    return moved;
}

// 向上移动
int moveUp(int board[SIZE][SIZE]) 
{
    int moved = 0;
    for (int j = 0; j < SIZE; j++) 
    {
        int temp[SIZE];
        for (int i = 0; i < SIZE; i++) {
            temp[i] = board[i][j];
        }
        mergeRow(temp);
        for (int i = 0; i < SIZE; i++) {
            if (board[i][j] != temp[i]) {
                moved = 1;
                break;
            }
        }
        for (int i = 0; i < SIZE; i++) {
            board[i][j] = temp[i];
        }
    }
    return moved;
}

// 向下移动
int moveDown(int board[SIZE][SIZE]) 
{
    int moved = 0;
    for (int j = 0; j < SIZE; j++) {
        int temp[SIZE];
        for (int i = 0; i < SIZE; i++) {
            temp[i] = board[SIZE - 1 - i][j];
        }
        mergeRow(temp);
        for (int i = 0; i < SIZE; i++) {
            if (board[SIZE - 1 - i][j] != temp[i]) {
                moved = 1;
                break;
            }
        }
        for (int i = 0; i < SIZE; i++) {
            board[SIZE - 1 - i][j] = temp[i];
        }
    }
    return moved;
}

// 随机生成新数字
void generateNewNumber(int board[SIZE][SIZE]) 
{
    int emptyCells = 0;
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++) 
        {
            if (board[i][j] == 0) {
                emptyCells++;
            }
        }
    }
    if (emptyCells > 0) 
    {
        int position = rand() % emptyCells;
        int count = 0;
        for (int i = 0; i < SIZE; i++) 
        {
            for (int j = 0; j < SIZE; j++) 
            {
                if (board[i][j] == 0)
                {
                    if (count == position) {
                        board[i][j] = (rand() % 10 == 0) ? 4 : 2;
                        return;
                    }
                    count++;
                }
            }
        }
    }
}

