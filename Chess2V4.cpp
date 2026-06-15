/*
    Author: Lucien Bar
    Date: 8th June 2026
    Purpose: Project 1
*/
// System Libraries
#include <iostream> // input output 
#include <iomanip> // formatting
#include <string> // string type
#include <cstring> // lets me use char arrays for cstrings
#include <fstream> // file manipulation
#include <cmath>
using namespace std;


// user libraries
class Game;
enum Turn {
    w,
    b
};
struct Move { // gives initial and final squares
    int iRow, iCol;
    int fRow, fCol;
};
// declare this so bishop can use
int Abs(int x);
// pieces
class Piece {
    private:
        char Color;
        char Type;
        bool null;
    public:
        // Constructors
        Piece() {
            null = true;
        }
        Piece(char color, char type) {
            Color = color;
            Type = type;
            null = false;
        }
        // getter
        char getColor() {
            return Color;
        }
        char getType() {
            return Type;
        }
        //setter
        void setColor(char color) {
            Color = color;
        }
        void setType(char type) {
            Type = type;
        }
        void setHist(Move move) {
            
        }
        // if a piece is present
        bool Null() {
            return null;
        }
        // move
        virtual bool move(Game *game, Move *move) {
            return false;
        }

};
// pawn
class Pawn : public Piece {
    private:
       
    public:
        // Constructor
        Pawn(char color) : Piece(color, 'P') {};
        // Move function
        bool move(Game *game, Move *move);
};
// king
class King : public Piece {
    private:

    public:
        // constructor
        King(char color) : Piece(color, 'K') {};
        // move validation
        bool move(Game *game, Move *move);
};
// Rook
class Rook : public Piece {
    private:

    public:
        // constructor
        Rook(char color) : Piece(color, 'R') {};
        // move validation
        bool move(Game *game, Move *move);
};
// Bishop
class Bishop : public Piece {
    private:

    public:
        // constructor
        Bishop(char color) : Piece(color, 'B') {};
        // move validation
        bool move(Game *game, Move *move);
};
// knight
class Knight : public Piece {
    private:

    public:
        // constructor
        Knight(char color) : Piece(color, 'N') {};
        // move validation
        bool move(Game *game, Move *move);
};
class Queen : public Piece {
    private:

    public:
        // constructor
        Queen(char color) : Piece(color, 'Q') {};
        // move validation
        bool move(Game *game, Move *move);
};
// declare before so I can use them in the classes
void newBoard(Piece board[8][8]);
// game
class Game {
    private:
        Piece board[8][8];
        Turn plyrTrn; // tells me who's turn it is
        bool gmovr; // whether game is over or not
        
    public:
        // constructor
        Game() {
            newBoard(board);
            plyrTrn = w;
            gmovr = false;
            //hist.move = {}; // initialize nothing
        }
        // getter
        Piece (*getBoard())[8] { // have to declare the size of the array
            return board;
        }
        
        Turn getTurn() {
            return plyrTrn;
        }
        bool getStatus() {
            return gmovr;
        }
        /*
        Hist getHist() {
            return hist;
        }
            */
        // setter
        void setBoard(Piece **newboard) {
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    board[i][j] = newboard[i][j]; // pass by address since newboard is a double pointer but board contains single pointers to pieces
                }
            }
        }    
        void setTurn(Turn turn) {
            plyrTrn = turn;
        }
        // apply a move
        void update(Move *move) {
            board[move->fRow][move->fCol] = board[move->iRow][move->iCol]; // copy over the piece to the final pos
            board[move->iRow][move->iCol] = Piece(); // construct a new null piece on the old spot
        }
};

// move function definitions after Game
bool Pawn::move(Game *game, Move *move) {
    Piece::setHist(*move); // update history
    bool valid = true;
    if (getColor() == 'w') { // white's turn
        // if first move for this pawn
        if (move->fCol == move->iCol && move->fRow == move->iRow - 2 && move->iRow == 6) { // if moving 2
            if (game->getBoard()[move->iRow - 1][move->iCol].Null() && game->getBoard()[move->iRow - 2][move->iCol].Null()) { // if squares are available
                valid = true;
            }
        }
        // if capturing
        if (game->getBoard()[move->fRow][move->fCol].getColor() == 'b') { // final square has a black piece on it
            if (move->fCol == move->iCol + 1 || move->fCol == move->iCol - 1) { // check left and rights first
                if (move->fRow == move->iRow - 1) { // check if the piece is moving up
                    // if it is moving left or right 1 and up 1, then its a valid move
                    valid = true;
                }
            }
        } else { // not capturing
            if (move->fCol == move->iCol && move->fRow == move->iRow - 1) {
                // just as long as it moves up one square
                valid = true;
            }
        }
    } else { // black's turn
        // same code copy pasted but replace the validation for capture and make sure the movements are negative so it's moving
        // down on the board instead of up.
        // if first move for this pawn
        if (move->fCol == move->iCol && move->fRow == move->iRow + 2 && move->iRow == 1) { // if moving 2
            if (game->getBoard()[move->iRow + 1][move->iCol].Null() && game->getBoard()[move->iRow + 2][move->iCol].Null() ) { // if squares are available
                valid = true;
            }
        }
        // if capturing
        if (game->getBoard()[move->fRow][move->fCol].getColor() == 'w') { 
            if (move->fCol == move->iCol + 1 || move->fCol == move->iCol - 1) { // check left and rights first
                if (move->fRow == move->iRow + 1) { // check if the piece is moving down
                    valid = true;
                }
            }
        } else { // not capturing
            if (move->fCol == move->iCol && move->fRow == move->iRow + 1) {
                valid = true;
            }
        }
    }
    return valid;
}
bool Queen::move(Game *game, Move *move) {
    Piece::setHist(*move); // update history
    bool valid = true;
    Rook rk = Rook((game->getTurn() == w) ? 'w' : 'b'); // get color
    Bishop bsp = Bishop((game->getTurn() == w) ? 'w' : 'b'); // get color
    if (rk.move(game, move) || bsp.move(game, move)) { // literally just combine rook and bishop
        valid = true;
    } else {
        // in case either flags as wrong
        cout << "\nInvalid queen move!\n";
        valid = false;
    }
    return valid;
}
bool Knight::move(Game *game, Move *move)  {
    Piece::setHist(*move); // update history
    bool valid = false;
    // if statements:
    if (move->fRow == move->iRow+1 || move->fRow == move->iRow-1 ) { // moves up or down 1
        if (move->fCol == move->iCol + 2 || move->fCol == move->iCol - 2) {
            valid = true;
        }
    } else if (move->fRow == move->iRow+2 || move->fRow == move->iRow-2) { // moves up or down 2
        if (move->fCol == move->iCol + 1 || move->fCol == move->iCol - 1) {
            valid = true;
        }
    }
    return valid;
}
bool Bishop::move(Game *game, Move *move) {
    Piece::setHist(*move); // update history
    bool valid = true;
    //if final pos on same diagonal as initial
    int delR = move->fRow - move->iRow;
    int delC = move-> fCol - move->iCol;
    // bishops are only allowed to live on squares where the absolute value of the step is equal
    if (Abs(delR) != Abs(delC)) {
        cout << "\nInvalid move! Bishops may only move on diagonals.\n";
        valid =  false;
    }
    // step variables
    int iR = (move->fRow > move->iRow) ? 1 : -1;
    int iC = (move->fCol > move->iCol) ? 1 : -1;
    // loop through diagonal
    for (int rpos = move->iRow + iR, cpos = move->iCol + iC; rpos != move->fRow && cpos != move->fCol; rpos+= iR, cpos += iC) {
        // make sure path iis clear
        if (!game->getBoard()[rpos][cpos].Null()) {
            cout << "\nInvalid move! Bishop cannot jump over other pieces.\n";
            valid = false;
        }
    }
    return valid;
}
bool Rook::move(Game *game, Move *move) {
    Piece::setHist(*move); // update history
    bool valid = true;
    if (move->fCol == move->iCol) { // if final pos on the same col as the rook
        // make a step variable
        int i = (move->fRow > move->iRow) ? 1 : -1;
        // loop through if its in a straight line
        for (int n = move->iRow + i; n != move->fRow; n += i) {
            // make sure nothing is in it's way
            if (!game->getBoard()[n][move->iCol].Null()) { 
                // if it is in a straight line
                cout << "\nInvalid move! Rook cannot jump over other pieces.\n";
                valid = false;
            }
        }
    } else if (move->fRow == move->iRow) { // if final pos on the same row as the rook
        // make a step variable
        int j = (move->fCol > move->iCol) ? 1 : -1;
        // loop through if it is a straight line
        for (int n = move->iCol + j; n != move->fCol; n += j) {
            // make sure nothing is in it's way
            if (!game->getBoard()[move->iRow][n].Null()) {
                cout << "\nInvalid move! Rook cannot jump over other pieces.\n";
                valid = false;
            }
        }
    } else {
        // not valid, assume the player screwed something up
        valid = false;
        cout << "\nInvalid move! Rook cannot move diagonally!\n";
    } 
    // return whether or not the move is allowed
    return valid;
}
bool King::move(Game *game, Move *move) {
    Piece::setHist(*move); // update history
    bool valid = true;
    // step variables
    int delR = move->fRow - move->iRow;
    int delC = move->fCol - move->iCol;
    // this is making sure it doesnt go more than one square away at a time
    if (delR >= -1 && delR <= 1 && delC >= -1 && delC <= 1 && !(delR == 0 && delC == 0)) {
        if (game->getTurn() == w) { // white's turn
            // if capturing or going to blank square
            if (game->getBoard()[move->fRow][move->fCol].getColor() != 'w') { // if the new square is not white
                // if not occupied by white
                valid = true;
            } else { // if the piece is occupied by white
                cout << "\nInvalid move! Cannot capture same color!\n";
                valid = false;
            }
        } else { // black's turn
            // if capturing or going to blank square
            if (game->getBoard()[move->fRow][move->fCol].getColor() != 'b') { // if the new square is not black
                // if not occupied by black
                valid = true;
            } else { // if the piece is occupied by black
                cout << "\nInvalid move! Cannot capture same color!\n";
                valid = false;
            }
        }
    } else {
        cout << "King can only move one square at a time!";
    }
    return valid;
};
// function prototypes 
void printBoard(Piece board[8][8]);
Move translate(string inp);

// main
int main() {
    // declare variables
    Game game;
    string inp;
    Piece board[8][8];
    // initialize
    newBoard(board);
    bool running = true;
    
    // Main loop
    while (running) {
        printBoard(game.getBoard());
        cout << (game.getTurn() == w ? "White" : "Black") << "'s turn.\n";
        cout << "Enter the move that the player makes seperated by a space (e.g. c4 e5):\n";
        getline(cin, inp);
        Move move = translate(inp);
        char type = board[move.iRow][move.iCol].getType();
        Piece &p = game.getBoard()[move.iRow][move.iCol];
        char color = p.getColor();
        bool legal = false;
        // check that the piece is allowed to be moved
        char curCol = (game.getTurn() == w) ? 'w' : 'b';
        if (p.Null() || p.getColor() != curCol) {
            cout << "\nYou aren't allowed to move that piece!\n";
        } else {
            switch(p.getType()) {
                case 'P': {
                    Pawn temp(color); 
                    legal = temp.move(&game, &move);
                    break; 
                } case 'K':  {
                    King temp(color);
                    legal = temp.move(&game, &move); 
                    break; 
                } case 'R': { 
                    Rook temp(color); 
                    legal = temp.move(&game, &move); 
                    break; 
                } case 'B': { 
                    Bishop temp(color); 
                    legal = temp.move(&game, &move); 
                    break; 
                } case 'N': { 
                    Knight temp(color); 
                    legal = temp.move(&game, &move); 
                    break; 
                } case 'Q': { 
                    Queen temp(color); 
                    legal = temp.move(&game, &move); 
                    break; 
                }
            }
            // if the move is allowed
            if (legal) {
                game.update(&move);
                game.setTurn(game.getTurn() == w ? b : w);
                // if the move is illegal
            } else {
                cout << "\nThat is an invalid move!\n";
            }
            // exit loop if game is over
            if (game.getStatus()) {
                running = false;
            }
        }
    }
    // exit
    return 0;
}

// functions
void newBoard(Piece board[8][8]) {
    // fill in blanks
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = Piece(); // null constructor
        }
    }
    // fill new board
    // fill pawns
    for (int i = 0; i < 8; i++) {
        board[1][i] = Piece('b', 'P');
        board[6][i] = Piece('w', 'P');
    }
    // fill black back rank
    board[0][0] = Piece('b','R');
    board[0][7] = Piece('b','R');
    board[0][1] = Piece('b','N');
    board[0][6] = Piece('b','N');
    board[0][2] = Piece('b','B');
    board[0][5] = Piece('b','B');
    board[0][3] = Piece('b','Q');
    board[0][4] = Piece('b','K');
    // fill white back rank
    board[7][0] = Piece('w','R');
    board[7][7] = Piece('w','R');
    board[7][1] = Piece('w','N');
    board[7][6] = Piece('w','N');
    board[7][2] = Piece('w','B');
    board[7][5] = Piece('w','B');
    board[7][3] = Piece('w','Q');
    board[7][4] = Piece('w','K');
}
void printBoard(Piece board[8][8]) {
    // put out the board with bounds so it's easier to read
    cout << "\n";
    cout << "  |‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾| \n";
    
    for (int i = 0; i < 8; i++) {
        cout << 8-i << " | " << setw(2);
        for (int j = 0; j < 8; j++) {
            if (board[i][j].getColor() == 'w') { // if its white
                switch(board[i][j].getType()) {
                    case 'P': cout << "P ";break;
                    case 'B': cout << "B ";break;
                    case 'R': cout << "R ";break;
                    case 'N': cout << "N ";break;
                    case 'K': cout << "K ";break;
                    case 'Q': cout << "Q ";break;
                }
            } else if (board[i][j].getColor() == 'b') { // if its black
                switch(board[i][j].getType()) {
                    case 'P': cout << "p ";break;
                    case 'B': cout << "b ";break;
                    case 'R': cout << "r ";break;
                    case 'N': cout << "n ";break;
                    case 'K': cout << "k ";break;
                    case 'Q': cout << "q ";break;
                }
            } else if (board[i][j].Null()) { // if there is no piece present
                cout << "  ";
            }
        }
        cout<< "|\n";
    }
    cout << "  |_________________| \n";
    cout << "    A B C D E F G H \n"; // formatting
}
int Abs(int x) {
    // custom absolute value function because calling it throws errors
    return (x < 0) ? -x : x;
}
// translates what the user inputs for a move
Move translate(string inp) {
    char arr[8] = {'a','b','c','d','e','f','g','h'};
    Move move;
    move.iCol = inp[0] - 'a'; // get the proper value
    move.iRow = 8-(inp[1] - '0');
    move.fCol = inp[3] - 'a';
    move.fRow = 8-(inp[4] - '0');
    return move; // return the move that was made
}