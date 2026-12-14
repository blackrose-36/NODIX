#include <iostream>
#include "moveHistory.h"

using namespace std;

// Constructor
MoveHistory::MoveHistory()
{
    head = nullptr;
}

// Destructor
MoveHistory::~MoveHistory()
{
    clearHistory();
}
// Add a new move to the end of history
void MoveHistory::addMove(int from, int to, char player)
{
    Node* newNode = new Node;

    newNode->move.from = from;
    newNode->move.to = to;
    newNode->move.player = player;

    newNode->next = nullptr;

    // If list is empty
    if (head == nullptr)
    {
        head = newNode;
        return;
    }

    // Find the last node
    Node* current = head;

    while (current->next != nullptr)
    {
        current = current->next;
    }

    // Connect new node at the end
    current->next = newNode;
}
// Display all recorded moves
void MoveHistory::displayHistory() const
{
    if (head == nullptr)
    {
        cout << "No moves recorded yet.\n";
        return;
    }

    Node* current = head;

    int moveNumber = 1;

    while (current != nullptr)
    {
        cout << "Move " << moveNumber << ": Player "
             << current->move.player;

        if (current->move.from == -1)
        {
            cout << " placed coin at position "
                 << current->move.to;
        }
        else
        {
            cout << " moved coin from position "
                 << current->move.from
                 << " to position "
                 << current->move.to;
        }

        cout << endl;

        current = current->next;
        moveNumber++;
    }
}
// Check whether history is empty
bool MoveHistory::isEmpty() const
{
    return head == nullptr;
}
// Delete all history nodes
void MoveHistory::clearHistory()
{
    Node* current = head;

    while (current != nullptr)
    {
        Node* temp = current;

        current = current->next;

        delete temp;
    }

    head = nullptr;
}
// Remove the most recent move from history
bool MoveHistory::removeLastMove()
{
    if (head == nullptr)
        return false;

    // Only one node exists
    if (head->next == nullptr)
    {
        delete head;
        head = nullptr;
        return true;
    }

    Node* current = head;

    // Find the second-last node
    while (current->next->next != nullptr)
    {
        current = current->next;
    }

    delete current->next;
    current->next = nullptr;

    return true;
}