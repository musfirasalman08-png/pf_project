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

// Key names used in handleInput (document: "pressedKey = LEFT", "pressedKey = DROP")
const int NO_KEY = 0, LEFT = 1, DROP = 2,
          RIGHT = 3, DOWN = 4, UP = 5,
          ENTER = 6, ESCAPE = 7;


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
int  pressedKey = NO_KEY; // the key the player pressed
int menuChoice = 0;
bool noSavedGame = false;
int frameCounter = 0;

// ============================================================
//  FUNCTION LIST
// ============================================================
// Owner A
bool loadPieces();
void resetGame();
void startNewGame();
void continueGame();
void gameOver();
void handleInput(sf::RenderWindow& window);
void updateGame();
void drawGame(sf::RenderWindow& window);
void drawBoard(sf::RenderWindow& window);
void drawSidePanel(sf::RenderWindow& window);
void drawNextPiece(sf::RenderWindow& window);
void drawMenu(sf::RenderWindow& window);
void drawGameOver(sf::RenderWindow& window);
// Owner B
bool canPlace(char testShape[4][4], int row, int col);
void spawnPiece();
void movePiece(int dRow, int dCol);
void rotatePiece();
void hardDrop();
void lockPiece();
void updateFalling();
int  getFallDelay();
// Owner C
int  clearLines();
void saveGame();
bool loadGame();
void clearSaveFile();

// ############################################################
// #                       OWNER A                            #
// ############################################################

// Feature 2: read pieces.txt into pieces[7][4][4].
// Document: first line = number of pieces (7), then every piece as 4 lines of
// 4 characters. Read the number first, then every character with fin >> ch
// inside three nested loops: piece, row and column.
// If the file is missing, return false (the game must show an error message).
bool loadPieces()
{
    std::ifstream fin("pieces.txt");
    // File missing: return false so main() shows the error
    if (!fin)
        return false;
    int count;
    char ch;
    fin >> count;                 // first line: number of pieces (7)
    for (int p = 0; p < count; p++)         // each piece
    {
        for (int r = 0; r < 4; r++)         // each row
        {
            for (int c = 0; c < 4; c++)     // each column
            {
                fin >> ch;                  // reads # or .
                pieces[p][r][c] = ch;
            }
        }
    }
    fin.close();
    return true;                  // loaded successfully
}

// New Game: score 0, lines 0, level 1, empty board (Feature 7).
void resetGame()
{
    score = 0;
    linesCleared = 0;
    level = 1;
    // empty the whole board
    for (int r = 0; r < 20; r++)
    {
        for (int c = 0; c < 10; c++)
        {
            board[r][c] = 0;
        }
    }
}

void startNewGame()
{
    noSavedGame = false;
    resetGame();                // fresh score, lines, level and empty board
    nextPiece = rand() % 7;     // pick the next piece randomly
    gameState = PLAYING;        // go from menu to the game
    spawnPiece();               // start the first piece from the top
}

// Continue: loadGame(); if there is no saved game, show "No saved game" on the menu.
void continueGame()
{
    noSavedGame = false;        // clear the old message

    if (loadGame())             // reads savegame.txt: score, lines, level, next piece, board
    {
        gameState = PLAYING;    // carry on where the game stopped
        spawnPiece();           // saved next piece falls from the top, a new next piece is chosen
    }
    else
    {
        noSavedGame = true;     // stay on the menu and show "No saved game"
    }
}

// A new piece does not fit at the top -> GAME OVER screen (Feature 6/7).
void gameOver()
{
    gameState = GAME_OVER;      // show the GAME OVER screen
    clearSaveFile();            // empty savegame.txt so a finished game can't be continued
}

// Feature 1/3: the input step of the loop.
void handleInput(sf::RenderWindow& window)
{
    pressedKey = NO_KEY; //clear the old key first
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Left || key->code == sf::Keyboard::Key::A)
                pressedKey = LEFT;
            else if (key->code == sf::Keyboard::Key::Right || key->code == sf::Keyboard::Key::D)
                pressedKey = RIGHT;
            else if (key->code == sf::Keyboard::Key::Down || key->code == sf::Keyboard::Key::S)
                pressedKey = DOWN;
            else if (key->code == sf::Keyboard::Key::Up || key->code == sf::Keyboard::Key::W)
                pressedKey = UP;
            else if (key->code == sf::Keyboard::Key::Space)
                pressedKey = DROP;
            else if (key->code == sf::Keyboard::Key::Enter)
                pressedKey = ENTER;
            else if (key->code == sf::Keyboard::Key::Escape)
                pressedKey = ESCAPE;
        }
    }
    switch (gameState)
    {
    case MENU:
        if (pressedKey == UP && menuChoice > 0)
            menuChoice--;
        if (pressedKey == DOWN && menuChoice < 2)
            menuChoice++;
        if (pressedKey == ENTER)
        {
            if (menuChoice == 0)
                startNewGame();
            else if (menuChoice == 1)
                continueGame();
            else
                window.close();
        }
        break;

    case PLAYING:
        if (pressedKey == LEFT)
            movePiece(0, -1);
        if (pressedKey == RIGHT)
            movePiece(0, 1);
        if (pressedKey == DOWN)
            movePiece(1, 0);
        if (pressedKey == UP)
            rotatePiece();
        if (pressedKey == DROP)
            hardDrop();
        if (pressedKey == ESCAPE)
        {
            saveGame();
            gameState = MENU;
        }
        break;

    case GAME_OVER:
        if (pressedKey == ENTER)
            gameState = MENU;
        break;
    }
}

// Feature 1: the update step of the loop.
void updateGame()
{
    switch (gameState)
    {
    case PLAYING:
        updateFalling();
        break;
    case MENU:
        break;
    case GAME_OVER:
        break;
    }
}

// Feature 2: draw the board with two nested loops, using colors[board[r][c]].
// Needs a visible grid and border.
void drawBoard(sf::RenderWindow& window)
{
    sf::RectangleShape block({ CELL - 2, CELL - 2 });
    // draw every cell of the board
    for (int r = 0; r < 20; r++)
    {
        for (int c = 0; c < 10; c++)
        {
            block.setFillColor(colors[board[r][c]]);
            block.setPosition({ BOARD_X + c * CELL + 1, BOARD_Y + r * CELL + 1 });
            window.draw(block);
        }
    }
    // draw the falling piece
    block.setFillColor(colors[currentPiece + 1]);
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (shape[r][c] == '#')
            {
                block.setPosition({ BOARD_X + (pieceCol + c) * CELL + 1,
                                   BOARD_Y + (pieceRow + r) * CELL + 1 });
                window.draw(block);
            }
        }
    }
    // draw the border
    sf::RectangleShape border({ 10 * CELL, 20 * CELL });
    border.setPosition({ BOARD_X, BOARD_Y });
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineColor(sf::Color::White);
    border.setOutlineThickness(2.f);
    window.draw(border);
}

// Feature 6: score, lines, level and the next piece.
void drawSidePanel(sf::RenderWindow& window)
{
    // load the font only once, not every frame
    static sf::Font font;
    static bool fontLoaded = false;
    if (!fontLoaded)
    {
        font.openFromFile("C:/Windows/Fonts/arial.ttf");
        fontLoaded = true;
    }
    sf::Text text(font, "", 24);
    text.setFillColor(sf::Color::White);

    text.setString("Score: " + std::to_string(score));
    text.setPosition({ 340.f, 40.f });
    window.draw(text);

    text.setString("Lines: " + std::to_string(linesCleared));
    text.setPosition({ 340.f, 90.f });
    window.draw(text);

    text.setString("Level: " + std::to_string(level));
    text.setPosition({ 340.f, 140.f });
    window.draw(text);

    text.setString("Next:");
    text.setPosition({ 340.f, 220.f });
    window.draw(text);
}

void drawNextPiece(sf::RenderWindow& window)
{
    sf::RectangleShape block({ CELL - 2, CELL - 2 });
    block.setFillColor(colors[nextPiece + 1]);
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (pieces[nextPiece][r][c] == '#')
            {
                block.setPosition({ 340.f + c * CELL, 260.f + r * CELL });
                window.draw(block);
            }
        }
    }
}

void drawMenu(sf::RenderWindow& window)
{
    static sf::Font font;
    static bool fontLoaded = false;
    if (!fontLoaded)
    {
        font.openFromFile("C:/Windows/Fonts/arial.ttf");
        fontLoaded = true;
    }
    sf::Text text(font, "TETRIS", 48);
    text.setFillColor(sf::Color::Cyan);
    text.setPosition({ 170.f, 100.f });
    window.draw(text);

    std::string options[3] = { "New Game", "Continue", "Exit" };
    text.setCharacterSize(32);
    for (int i = 0; i < 3; i++)
    {
        if (i == menuChoice)
            text.setFillColor(sf::Color::Yellow);
        else
            text.setFillColor(sf::Color::White);

        text.setString(options[i]);
        text.setPosition({ 190.f, 250.f + i * 60.f });
        window.draw(text);
    }
    if (noSavedGame)
    {
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::Red);
        text.setString("No saved game");
        text.setPosition({ 190.f, 450.f });
        window.draw(text);
    }
}

// Shows "GAME OVER", the final score and "Press Enter".
void drawGameOver(sf::RenderWindow& window)
{
    static sf::Font font;
    static bool fontLoaded = false;
    if (!fontLoaded)
    {
        font.openFromFile("C:/Windows/Fonts/arial.ttf");
        fontLoaded = true;
    }
    sf::Text text(font, "GAME OVER", 48);
    text.setFillColor(sf::Color::Red);
    text.setPosition({ 110.f, 200.f });
    window.draw(text);

    text.setString("Final Score: " + std::to_string(score));
    text.setCharacterSize(28);
    text.setFillColor(sf::Color::White);
    text.setPosition({ 130.f, 290.f });
    window.draw(text);

    text.setString("Press Enter");
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::Yellow);
    text.setPosition({ 175.f, 360.f });
    window.draw(text);
}

// Feature 1: the draw step of the loop.
void drawGame(sf::RenderWindow& window)
{
    // Basic SFML rendering only; Owner A will add the board, menu and other screens.
    window.clear(sf::Color(25, 25, 45));
    switch (gameState)
    {
    case MENU:
        drawMenu(window);
        break;
    case PLAYING:
        drawBoard(window);
        drawSidePanel(window);
        drawNextPiece(window);
        break;
    case GAME_OVER:
        drawGameOver(window);
        break;
    }
    window.display();
}

// ############################################################
// #                       OWNER B                            #
// ############################################################

// Check every '#' cell of the 4 x 4 box: boardRow = row + r, boardCol = col + c.
// It does NOT fit if boardCol < 0 or >= 10, boardRow >= 20,
// or board[boardRow][boardCol] != 0. ('.' cells may stick out.)
bool canPlace(char testShape[4][4], int row, int col)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (testShape[r][c] == '#')
            {
                int boardrow = row + r;
                int boardcol = col + c;

                if (boardcol < 0 || boardcol >= COLS ||
                    boardrow < 0 || boardrow >= ROWS)
                    return false;

                if (board[boardrow][boardcol] != 0)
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
    int delay = START_FALL_DELAY -
                (level - START_LEVEL) * FALL_STEP;

    if (delay < MIN_FALL_DELAY)
        delay = MIN_FALL_DELAY;

    return delay;
}

// ############################################################
// #                       OWNER C                            #
// ############################################################

// After every lock: check from the bottom row up; a full row (all 10 cells
// not 0) disappears, every row above moves down, the top row becomes empty.
// Check the same row again after removing one. Count the rows cleared and
// give points: 1 row 100, 2 rows 300, 3 rows 500, 4 rows 800.
    
int clearLines()
{
    int cleared = 0;

    for (int r = ROWS - 1; r >= 0; r--)
    {
        bool full = true;

        for (int c = 0; c < COLS; c++)
            if (board[r][c] == 0)
                full = false;

        if (full)
        {
            cleared++;

            for (int i = r; i > 0; i--)
                for (int c = 0; c < COLS; c++)
                    board[i][c] = board[i - 1][c];

            for (int c = 0; c < COLS; c++)
                board[0][c] = 0;

            r++;
        }
    }

    linesCleared += cleared;

    if (cleared == 1) 
    score += POINTS_1;
    else if (cleared == 2) 
    score += POINTS_2;
    else if (cleared == 3)
     score += POINTS_3;
    else if (cleared == 4)
     score += POINTS_4;

    return cleared;
}


// Esc while playing: write savegame.txt.
// Line 1: score, lines, level   Line 2: next piece (0 to 6)
// Lines 3 to 22: the 20 board rows, 10 numbers each separated by spaces.
// The falling piece is not saved.

void saveGame()
{
    std::ofstream fout("savegame.txt");

    if (!fout)
        return;

    fout << score << " " << linesCleared << " " << level << std::endl;
    fout << nextPiece << std::endl;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
            fout << board[r][c] << " ";

        fout << std::endl;
    }

    fout.close();
}

// Continue: read savegame.txt back. Return false if there is no saved game.

bool loadGame()
{
    std::ifstream fin("savegame.txt");

    if (!fin)
        return false;

    if (!(fin >> score >> linesCleared >> level >> nextPiece))
        return false;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (!(fin >> board[r][c]))
                return false;
        }
    }

    fin.close();
    return true;
}


// When a game ends, empty savegame.txt (open it with ofstream and close it
// straight away).
void clearSaveFile()
{
    std::ofstream fout("savegame.txt");
    fout.close();
}

// ############################################################
// #                          main                            #
// ############################################################

int main()
{
    srand(time(0));                       // random numbers (document, 2.1)

    // Window (document, 2.1)
    sf::RenderWindow window(sf::VideoMode({520, 640}), "Tetris");
    window.setFramerateLimit(60);         // keeps the game speed the same on every laptop

    if (!loadPieces())
{
    std::cout << "Error: Cannot load pieces.txt";
    return 1;
}

    while (window.isOpen())               // the game loop: input, update, draw
    {
        handleInput(window);
        updateGame();
        drawGame(window);
    }
    return 0;
}
