
#include "undoStack.h"

// Constructor
UndoStack::UndoStack()
{
    topNode = nullptr;
}

// Destructor
UndoStack::~UndoStack()
{
    clear();
}

// Check whether stack is empty
bool UndoStack::isEmpty() const
{
    return topNode == nullptr;
}

// Add a new action to the stack
void UndoStack::push(int from, int to, char player)
{
    Node* newNode = new Node;

    newNode->move.from = from;
    newNode->move.to = to;
    newNode->move.player = player;

    newNode->next = topNode;

    topNode = newNode;
}

// Remove the latest action
bool UndoStack::pop(UndoMove& move)
{
    if (isEmpty())
        return false;

    Node* temp = topNode;

    move = temp->move;

    topNode = topNode->next;

    delete temp;

    return true;
}

// Remove all nodes
void UndoStack::clear()
{
    UndoMove move;

    while (pop(move))
    {
        // Keep removing nodes until stack is empty
    }
}
