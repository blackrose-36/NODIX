#include <iostream>
#include "moveHistory.h"

using namespace std;

int main()
{
    MoveHistory history;

    cout << "===== NODIX MOVE HISTORY TESTING =====\n\n";

    // Test 1: Initially empty
    cout << "Test 1 - Initially empty: ";
    cout << (history.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 2: Add first move
    history.addMove(-1, 0, 'X');

    cout << "Test 2 - Add first move: ";
    cout << (!history.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 3: Add more moves
    history.addMove(-1, 4, 'O');
    history.addMove(-1, 1, 'X');

    cout << "Test 3 - Add multiple moves: ";
    cout << (!history.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 4: Display history
    cout << "\nTest 4 - Display history:\n";
    history.displayHistory();

    // Test 5: Clear history
    history.clearHistory();

    cout << "\nTest 5 - Clear history: ";
    cout << (history.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 6: Display empty history
    cout << "\nTest 6 - Display empty history:\n";
    history.displayHistory();

    // Test 7: Add movement record
    history.addMove(4, 5, 'O');

    cout << "\nTest 7 - Add movement record: ";
    cout << (!history.isEmpty() ? "PASS" : "FAIL") << endl;
    // Test 8: Add another move
    history.addMove(-1, 2, 'X');

    cout << "\nTest 8 - Add another move: ";
    cout << (!history.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 9: Remove latest move
    bool result = history.removeLastMove();

    cout << "Test 9 - Remove latest move: ";
    cout << (result && !history.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 10: Remove remaining move
    result = history.removeLastMove();

    cout << "Test 10 - Remove last remaining move: ";
    cout << (result && history.isEmpty() ? "PASS" : "FAIL") << endl;

    // Test 11: Reject removal from empty history
    result = history.removeLastMove();

    cout << "Test 11 - Reject removal from empty history: ";
    cout << (!result ? "PASS" : "FAIL") << endl;

    cout << "\n===== TESTING COMPLETED =====\n";

    return 0;
}
