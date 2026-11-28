#ifndef MOVEHISTORY_H
#define MOVEHISTORY_H

// Information about one move
struct MoveRecord
{
    int from;
    int to;
    char player;
};

// Move History using Linked List
class MoveHistory
{
private:
    struct Node
    {
        MoveRecord move;
        Node* next;
    };

    Node* head;

public:
    MoveHistory();
    ~MoveHistory();

    void addMove(int from, int to, char player);
    void displayHistory() const;
    bool isEmpty() const;
    void clearHistory();
};

#endif