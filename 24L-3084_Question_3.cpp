//// l243084_Question_3.cpp
//// --------------------------------------------------------------
//// Project: Tic-Tac-Toe Game
//// Description: Console-based Tic-Tac-Toe game for two players.
////              Player 1 uses 'X' and Player 2 uses 'O'.
////              Players take alternate turns until someone wins 
////              or the board is full (draw).
//// --------------------------------------------------------------
//
//#include <iostream>
//#include <cctype>
//#include <windows.h>
//#include <iomanip>
//
//using namespace std;
//
//// --------------------------------------------------------------
//// Function: setColor
//// Purpose:  Sets the console text color using Windows API codes.
//// --------------------------------------------------------------
//void setColor(int color) {
//    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
//}
//
//// --------------------------------------------------------------
//// Constants defining grid size and player marks
//// --------------------------------------------------------------
//const int GRID_SIZE = 3;
//const char PLAYER1_MARK = 'X';
//const char PLAYER2_MARK = 'O';
//const char EMPTY_CELL = ' ';
//
//// --------------------------------------------------------------
//// Function: initializeBoard
//// Purpose:  Initializes the 3x3 board with empty cells.
//// --------------------------------------------------------------
//void initializeBoard(char board[GRID_SIZE][GRID_SIZE]) {
//    for (int i = 0; i < GRID_SIZE; i++) {
//        for (int j = 0; j < GRID_SIZE; j++) {
//            board[i][j] = EMPTY_CELL;
//        }
//    }
//}
//
//// --------------------------------------------------------------
//// Function: displayBoard
//// Purpose:  Prints the current game board in a clean grid format.
//// --------------------------------------------------------------
//void displayBoard(const char board[GRID_SIZE][GRID_SIZE]) {
//        static int displayCount = 0; 
//        displayCount++;
//        if (displayCount > 1) {
//            system("cls");
//        }
//    setColor(14);
//
//    for (int i = 0; i < 5; i++) cout << endl;
//
//    string padding = "                                             ";
//
//    cout << padding << "     1   2   3" << endl;
//    cout << padding << "   +---+---+---+" << endl;
//
//    for (int i = 0; i < GRID_SIZE; i++) {
//        cout << padding << " " << (i + 1) << " ";
//        for (int j = 0; j < GRID_SIZE; j++) {
//            if (board[i][j] == PLAYER1_MARK)
//                setColor(10);
//            else if (board[i][j] == PLAYER2_MARK)
//                setColor(12);
//            else
//                setColor(7);
//            cout << "| " << board[i][j] << " ";
//        }
//        setColor(14);
//        cout << "|" << endl;
//        cout << padding << "   +---+---+---+" << endl;
//    }
//
//    setColor(7);
//    cout << endl;
//}
//
//
//// --------------------------------------------------------------
//// Function: isCellEmpty
//// Purpose:  Checks whether a given cell on the board is empty.
//// --------------------------------------------------------------
//bool isCellEmpty(const char board[GRID_SIZE][GRID_SIZE], int row, int col) {
//    return board[row][col] == EMPTY_CELL;
//}
//
//// --------------------------------------------------------------
//// Function: isValidMove
//// Purpose:  Validates whether the selected cell is within bounds
////           and not already occupied.
//// --------------------------------------------------------------
//bool isValidMove(const char board[GRID_SIZE][GRID_SIZE], int row, int col) {
//    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
//        return false;
//    return isCellEmpty(board, row, col);
//}
//
//// --------------------------------------------------------------
//// Function: makeMove
//// Purpose:  Places the player's mark (X or O) at the given position.
//// --------------------------------------------------------------
//void makeMove(char board[GRID_SIZE][GRID_SIZE], int row, int col, char mark) {
//    board[row][col] = mark;
//}
//
//// --------------------------------------------------------------
//// Function: checkWin
//// Purpose:  Checks whether the given player has achieved a win.
////           A win occurs when a player has 3 marks in a row,
////           column, or diagonal.
//// --------------------------------------------------------------
//bool checkWin(const char board[GRID_SIZE][GRID_SIZE], char mark) {
//    // Check rows
//    for (int i = 0; i < GRID_SIZE; i++) {
//        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark)
//            return true;
//    }
//
//    // Check columns
//    for (int j = 0; j < GRID_SIZE; j++) {
//        if (board[0][j] == mark && board[1][j] == mark && board[2][j] == mark)
//            return true;
//    }
//
//    // Check diagonals
//    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark)
//        return true;
//    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)
//        return true;
//
//    return false;
//}
//
//// --------------------------------------------------------------
//// Function: isBoardFull
//// Purpose:  Determines if the board is full (draw condition).
//// --------------------------------------------------------------
//bool isBoardFull(const char board[GRID_SIZE][GRID_SIZE]) {
//    for (int i = 0; i < GRID_SIZE; i++) {
//        for (int j = 0; j < GRID_SIZE; j++) {
//            if (board[i][j] == EMPTY_CELL)
//                return false;
//        }
//    }
//    return true;
//}
//
//// --------------------------------------------------------------
//// Function: clearInputBuffer
//// Purpose:  Clears invalid input to avoid infinite input loops.
//// --------------------------------------------------------------
//void clearInputBuffer() {
//    cin.clear();
//    while (cin.get() != '\n');
//}
//
//// --------------------------------------------------------------
//// Function: getPlayerMove
//// Purpose:  Handles player input, validates it, and updates board.
//// Returns:  True if move is valid and executed, otherwise false.
//// --------------------------------------------------------------
//bool getPlayerMove(char board[GRID_SIZE][GRID_SIZE], int playerNum, char mark) {
//    int row, col;
//
//    setColor(9);
//    cout << "Player " << playerNum << " (" << mark << "), enter your move:" << endl;
//    setColor(7);
//
//    cout << "Row (1-3): ";
//    cin >> row;
//    if (cin.fail()) {
//        clearInputBuffer();
//        setColor(12);
//        cout << "Invalid input! Please enter numbers only." << endl;
//        setColor(7);
//        return false;
//    }
//
//    cout << "Column (1-3): ";
//    cin >> col;
//    if (cin.fail()) {
//        clearInputBuffer();
//        setColor(12);
//        cout << "Invalid input! Please enter numbers only." << endl;
//        setColor(7);
//        return false;
//    }
//
//    row--;
//    col--;
//
//    if (!isValidMove(board, row, col)) {
//        setColor(13);
//        cout << "Invalid move! Cell is either occupied or out of bounds." << endl;
//        setColor(7);
//        return false;
//    }
//
//    makeMove(board, row, col, mark);
//    return true;
//}
//
//// --------------------------------------------------------------
//// Function: displayInstructions
//// Purpose:  Displays the basic rules and objective of the game.
//// --------------------------------------------------------------
//void displayInstructions() {
//    setColor(11);
//    cout << "\n========================================================================================================================\n";
//    cout << "                                               TIC-TAC-TOE GAME RULES    ";
//    cout << "\n========================================================================================================================\n";
//    setColor(7);
//    cout << "Player 1: X   |   Player 2: O" << endl;
//    cout << "Players take turns placing their marks." << endl;
//    cout << "The first player to align 3 marks (row, column, or diagonal)" << endl;
//    cout << "wins the game. If the board fills up, it's a draw." << endl;
//    setColor(11);
//    cout << "------------------------------------------------------------------------------------------------------------------------\n";
//    setColor(7);
//    setColor(11);
//    cout << "         \n            GAME  STARTS!        \n";
//    setColor(7);
//}
//
//// --------------------------------------------------------------
//// Function: playGame
//// Purpose:  Core gameplay loop controlling turns, validation,
////           win/draw checks, and switching between players.
//// --------------------------------------------------------------
//void playGame() {
//    char board[GRID_SIZE][GRID_SIZE];
//    initializeBoard(board);
//
//    int currentPlayer = 1;
//    char currentMark = PLAYER1_MARK;
//    bool gameOver = false;
//
//    displayInstructions();
//    displayBoard(board);
//
//    // Main game loop
//    while (!gameOver) {
//        if (!getPlayerMove(board, currentPlayer, currentMark))
//            continue;
//
//        displayBoard(board);
//
//        // Check for win condition
//        if (checkWin(board, currentMark)) {
//            setColor(10);
//            cout << setw(50) << "\nPLAYER " << currentPlayer << " (" << currentMark << ") WINS!\n  " ;
//      
//            setColor(7);
//            gameOver = true;
//            break;
//        }
//
//        // Check for draw condition
//        if (isBoardFull(board)) {
//            setColor(14);
//            cout << setw(50) << "\nGAME DRAWN!\n";
//            setColor(7);
//            gameOver = true;
//            break;
//        }
//
//        // Switch turns
//        if (currentPlayer == 1) {
//            currentPlayer = 2;
//            currentMark = PLAYER2_MARK;
//        }
//        else {
//            currentPlayer = 1;
//            currentMark = PLAYER1_MARK;
//        }
//    }
//}
//
//// --------------------------------------------------------------
//// Function: main
//// Purpose:  Entry point. Runs the game and allows replay option.
//// --------------------------------------------------------------
//int main() {
//    char playAgain;
//
//    do {
//        playGame();
//        setColor(9);
//        cout << "\nDo you want to play again? (y/n): ";
//        setColor(7);
//        cin >> playAgain;
//        clearInputBuffer();
//    } while (tolower(playAgain) == 'y');
//
//    setColor(10);
//    cout << "\nThank you for playing Tic-Tac-Toe!" << endl;
//    setColor(7);
//    return 0;
//}
