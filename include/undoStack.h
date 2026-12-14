
#ifndef UNDOSTACK_H
#define UNDOSTACK_H

// Information about one game action
struct UndoMove
{
    int from;
    int to;
    char player;

    // Previous game state
    char previousPlayer;
    char previousWinner;

    int previousXCoins;
    int previousOCoins;
};

// Stack class
class UndoStack
{
private:

    // Node of the linked list
    struct Node
    {
        UndoMove move;
        Node* next;
    };

    Node* topNode;

public:

    UndoStack();

    ~UndoStack();

    bool isEmpty() const;

    void push(int from, int to, char player,
          char previousPlayer, char previousWinner,
          int previousXCoins, int previousOCoins);
    bool pop(UndoMove& move);

    void clear();
};

#endif
