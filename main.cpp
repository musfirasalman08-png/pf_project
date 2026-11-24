#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
using namespace std;
// ============================================================
//  GAME VALUES (table in Section 4 of the document)
// ============================================================
const float CELL = 30.f;                  // one cell is 30 x 30 pixels
const float BOARD_X = 20.f, BOARD_Y = 20.f; // top-left corner of the board
const int ROWS = 20;                      // board size: 10 columns x 20 rows
const int COLS = 10;
const int START_ROW = 0;                  // new piece starts at row 0, column 3
const int START_COL = 3;
const int POINTS_1 = 100, POINTS_2 = 300, POINTS_3 = 500, POINTS_4 = 800;
const int START_FALL_DELAY = 30;          // 1 row every 30 frames on level 1
const int FALL_STEP = 5;                  // each new level is 5 frames faster
const int MIN_FALL_DELAY = 5;             // never faster than 5
const int START_LEVEL = 1;
const int LINES_PER_LEVEL = 10;           // level goes up every 10 lines

// Game states (Feature 7)
const int MENU = 0, PLAYING = 1, GAME_OVER = 2;

// Key names used in handleInput (document: "pressedKey = LEFT", "pressedKey = DROP")
const int NO_KEY = 0, LEFT = 1, DROP = 2;
// TODO (A): add RIGHT, DOWN, ROTATE, ENTER, ESCAPE ... for the other keys

// Colours: one for every number that can be in the board (document, 2.1)
sf::Color colors[8] = { sf::Color(25, 25, 45), // 0: empty cell
                        sf::Color::Cyan,       // 1: I
                        sf::Color::Yellow,     // 2: O
                        sf::Color(170, 90, 255), // 3: T (purple)
                        sf::Color::Green,      // 4: S
                        sf::Color::Red,        // 5: Z
                        sf::Color::Blue,       // 6: J
                        sf::Color(255, 150, 0) }; // 7: L (orange)

// ============================================================
//  SHARED GAME DATA (names from the document)
// ============================================================
char pieces[7][4][4];     // the 7 pieces from pieces.txt ('#' block, '.' empty)
int  board[20][10];       // 0 = empty, 1 to 7 = piece number + 1

int  gameState = MENU;
int  score = 0, linesCleared = 0, level = START_LEVEL;

int  currentPiece = 0;    // number of the falling piece
int  nextPiece = 0;       // shown in the side panel
char shape[4][4];         // current shape (changes when it rotates)
int  pieceRow = 0, pieceCol = 0;   // position of the 4 x 4 box on the board
int  pressedKey = NO_KEY;
int frameCounter=0 ;// the key the player pressed
// TODO (B): a frame counter for the falling speed
// ############################################################
// #                       OWNER B                            #
// ############################################################

// Check every '#' cell of the 4 x 4 box: boardRow = row + r, boardCol = col + c.
// It does NOT fit if boardCol < 0 or >= 10, boardRow >= 20,
// or board[boardRow][boardCol] != 0. ('.' cells may stick out.)
bool canPlace(char testShape[4][4], int row, int col)
{
    for(int r=0 ; r<4 ; r++){
        for(int c=0 ; c<4 ; c++){
            if(testShape[r][c]=='#'){
                int boardrow=row+r;
                int boardcol=col+c;
                if(boardcol<0 || boardcol>= COLS || boardrow >= ROWS)
                    return false;
                if(board[boardrow][boardcol]!=0)
                    return false;
            }
        }
    }
    return true;
}

// Next piece becomes the falling piece at row 0, column 3; choose a new
// random next piece with rand() % 7. If it does not fit -> game over.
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

// Left/Right move one column, Down one row. If it does not fit, ignore the key.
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

// Up rotates clockwise: newShape[r][c] = shape[3 - c][r] into a copy first,
// keep the copy only if it fits.
void rotatePiece()
{
    char newShape[4][4];
    for(int r=0 ; r<4 ; r++ ){
        for(int c=0 ; c<4 ; c++){
            newshape[r][c]=shape[3-c][r];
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

// Space: straight down as far as it can, locks at once.
void hardDrop()
{
    while(canPlace(shape, peiceRow+1,pieceCol))
    {
        pieceRow++;
    }
    lockPiece();
}

// Copy the blocks into board (piece number + 1), call clearLines(),
// update the level, then start the next piece.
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

// One row every getFallDelay() frames; when it cannot move down, lock it.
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

// Level goes up every 10 lines; 30, 25, 20 ... frames, never below 5.
int getFallDelay()
{
    int delay =START_FALL_DELAY - (level-START_LEVEL)*FALL_STEP;
     if(delay < MIN_FALL_DELAY)
        delay = MIN_FALL_DELAY;
    return START_FALL_DELAY;
}
int main()
{
    spawnPiece();
    movePiece(0,-1);
    cout<<pieceCol;
}
