#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
using namespace std;
const float CELL = 30.f;
const float BOARD_X = 20.f, BOARD_Y = 20.f;
const int ROWS = 20;
const int COLS = 10;
const int START_ROW = 0;
const int START_COL = 3;
const int POINTS_1 = 100, POINTS_2 = 300, POINTS_3 = 500, POINTS_4 = 800;
const int START_FALL_DELAY = 30;
const int FALL_STEP = 5;
const int MIN_FALL_DELAY = 5;
const int START_LEVEL = 1;
const int LINES_PER_LEVEL = 10;
const int MENU = 0, PLAYING = 1, GAME_OVER = 2;
const int NO_KEY = 0, LEFT = 1, DROP = 2;

sf::Color colors[8] = { sf::Color(25, 25, 45),
                        sf::Color::Cyan,
                        sf::Color::Yellow,
                        sf::Color(170, 90, 255),
                        sf::Color::Green,
                        sf::Color::Red,
                        sf::Color::Blue,
                        sf::Color(255, 150, 0) };


char pieces[7][4][4];
int  board[20][10];
int  gameState = MENU;
int  score = 0, linesCleared = 0, level = START_LEVEL;

int  currentPiece = 0;
int  nextPiece = 0;
char shape[4][4];
int  pieceRow = 0, pieceCol = 0;
int  pressedKey = NO_KEY;
int frameCounter=0 ;

bool canPlace(char testShape[4][4], int row, int col)
{
    for(int r=0 ; r<4 ; r++){
        for(int c=0 ; c<4 ; c++){
            if(testShape[r][c]=='#'){
                int boardrow=row+r;
                int boardcol=col+c;
                if(boardcol < 0 || boardcol >= COLS || boardrow < 0 || boardrow >= ROWS)
                  return false;
                if(board[boardrow][boardcol]!=0)
                    return false;
            }
        }
    }
    return true;
}


void spawnPiece()
{
    currentPiece=nextPiece;
    for(int r=0 ; r<4 ; r++){
        for(int c=0 ; c<4 ; c++){
            shape[r][c]=pieces[currentPiece][r][c];
        }
    }
     pieceRow=START_ROW;
     pieceCol=START_COL;
     nextPiece=rand()%7;
      frameCounter=0;
     if(!canPlace(shape, pieceRow, pieceCol))
        gameOver();
}


void movePiece(int dRow, int dCol)
{
   int newRow= pieceRow+dRow;
   int newCol=pieceCol+dCol;
   if(canPlace(shape,newRow,newCol))
   {
       pieceRow=newRow;
       pieceCol=newCol;
   }
}


void rotatePiece()
{
    char newShape[4][4];
    for(int r=0 ; r<4 ; r++ ){
        for(int c=0 ; c<4 ; c++){
            newShape[r][c] = shape[3-c][r];
        }
    }
    if(canPlace(newShape,pieceRow,pieceCol)){
        for(int r=0 ; r<4 ; r++){
            for(int c=0 ; c<4 ; c++){
             shape[r][c]=newShape[r][c];
            }
        }
    }
}


void hardDrop()
{
    while(canPlace(shape, pieceRow+1, pieceCol))
    {
        pieceRow++;
    }
    lockPiece();
}

void lockPiece()
{
    for(int r=0 ; r<4 ; r++){
        for(int c=0 ; c<4 ; c++){
            if(shape[r][c]=='#')
            board[pieceRow+r][pieceCol+c]=currentPiece+1;
        }
    }
    clearLines();
    level=START_LEVEL+linesCleared/LINES_PER_LEVEL;
    spawnPiece();
}

void updateFalling()
{
    frameCounter++;
    if(frameCounter>=getFallDelay())
    {
       frameCounter=0;
       if(canPlace(shape,pieceRow+1,pieceCol))
            pieceRow++;
        else
            lockPiece();

    }
}

int getFallDelay()
{
    int delay =START_FALL_DELAY - (level-START_LEVEL)*FALL_STEP;
     if(delay < MIN_FALL_DELAY)
        delay = MIN_FALL_DELAY;
    return delay;
}
int main()
{
    spawnPiece();
    movePiece(0,-1);
    cout<<pieceCol;
}
