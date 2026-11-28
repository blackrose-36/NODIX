
#ifndef UNDOSTACK_H
#define UNDOSTACK_H

// Information about one game action
struct UndoMove
{
    int from;
    int to;
    char player;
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

    void push(int from, int to, char player);

    bool pop(UndoMove& move);

    void clear();
};

#endif
