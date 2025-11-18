#include "Bank.h"

int main()
{
    srand((unsigned)time(NULL));
    Bank::menu();
    cout << "Deposit 2000 in A\n";
    deposit(A, 2000);

    cout << "Deposit 1500 in B\n";
    deposit(B, 1500);

    cout << "Withdraw 1000 from A\n";
    withdraw(A, 1000);

    cout << "Withdraw 300 from B\n";
    withdraw(B, 300);

    cout << "Transfer 500 from A to B\n";
    A.balance = A.balance - 500;
    B.balance = B.balance + 500;

    cout << "Updating PIN for A...\n";
    updatePIN(A);

    cout << "Updating Phone for B...\n";
    updatePhone(B);

    cout << "Updating Address for C...\n";
    updateAddress(C);

    cout << "Apply 5% Interest to all\n";
    Bank arr[3] = { A, B, C };
    applyInterest(arr, 3, 5);

    cout << "\nOperator Testing...\n";

    cout << "A == B: " << (A == B) << endl;
    cout << "A != B: " << (A != B) << endl;

    cout << "A < B: " << (A < B) << endl;
    cout << "A > B: " << (A > B) << endl;

    cout << "A + 500:\n";
    Bank A2 = A + 500;
    show(A2);

    cout << "B - 200:\n";
    Bank B2 = B - 200;
    show(B2);

    cout << "C * 2:\n";
    Bank C2 = C * 2;
    show(C2);

    cout << "C / 2:\n";
    Bank C3 = C / 2;
    show(C3);

    cout << "A % 100:\n";
    Bank A3 = A % 100;
    show(A3);

    cout << "++A:\n";
    ++A;
    show(A);

    cout << "A++:\n";
    A++;
    show(A);

    cout << "--B:\n";
    --B;
    show(B);

    cout << "B--:\n";
    B--;
    show(B);

    cout << "A && B: " << (A && B) << endl;
    cout << "A || C: " << (A || C) << endl;

    return 0;
}
