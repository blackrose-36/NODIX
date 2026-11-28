
#include <iostream>
#include "undoStack.h"

using namespace std;

int main()
{
    UndoStack stack;
    UndoMove move;

    cout << "===== NODIX UNDO STACK TESTING =====\n\n";

    // Test 1: Initially empty
    cout << "Test 1 - Initially empty: ";
    cout << (stack.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 2: Push first action
    stack.push(-1, 0, 'X');

    cout << "Test 2 - Push first action: ";
    cout << (!stack.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 3: Push second action
    stack.push(-1, 4, 'O');

    cout << "Test 3 - Push second action: ";
    cout << (!stack.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 4: Pop latest action
    bool result = stack.pop(move);

    cout << "Test 4 - Pop latest action: ";
    cout << (result && move.to == 4 && move.player == 'O'
             ? "PASS" : "FAIL") << endl;

    // Test 5: Pop previous action
    result = stack.pop(move);

    cout << "Test 5 - Pop previous action: ";
    cout << (result && move.to == 0 && move.player == 'X'
             ? "PASS" : "FAIL") << endl;

    // Test 6: Stack empty after popping
    cout << "Test 6 - Stack empty: ";
    cout << (stack.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 7: Pop from empty stack
    cout << "Test 7 - Reject pop from empty stack: ";
    cout << (!stack.pop(move) ? "PASS" : "FAIL") << endl;

    // Test 8: Clear stack
    stack.push(-1, 2, 'X');
    stack.push(2, 5, 'O');
    stack.clear();

    cout << "Test 8 - Clear stack: ";
    cout << (stack.isEmpty() ? "PASS" : "FAIL") << endl;

    cout << "\n===== TESTING COMPLETED =====\n";

    return 0;
}
