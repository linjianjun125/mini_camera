#ifndef __GAME_2048_H
#define __GAME_2048_H



#define SIZE 4


void initBoard(int board[SIZE][SIZE]);
int canMove(int board[SIZE][SIZE]) ;
void mergeRow(int row[SIZE]) ;
int moveLeft(int board[SIZE][SIZE]);
int moveRight(int board[SIZE][SIZE]) ;
int moveUp(int board[SIZE][SIZE]) ;
int moveDown(int board[SIZE][SIZE]) ;
void generateNewNumber(int board[SIZE][SIZE]) ;


#endif

