
#ifndef BOARD_H
#define BOARD_H

class Board
{
private:
    char board[3][3];

public:
    void initializeBoard();
    void displayBoard() const;
    void displayPositions() const;

    bool isValidPosition(int position) const;
    bool isPositionEmpty(int position) const;

    bool placePiece(int position, char symbol);
    bool movePiece(int from, int to, char symbol);
    char getPosition(int position) const;
    bool removePiece(int position, char symbol);
};

#endif

