#ifndef BANK_H
#define BANK_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

struct Bank
{
private:
    string name;
    string address;
    string cnic;
    string phone;
    string pin;
    int id;
    float balance;
    const float Each_Amount = 50000.0;
    static int total_deposit;
    static int total_withdraw;
    static int total_accounts;
    static int next_id;
    static float final_Amount;

public:

    friend void createAccount(Bank& obj);
    friend void deposit(Bank& obj, float amt);
    friend void withdraw(Bank& obj, float amt);
    friend void show(const Bank& obj);
    friend void loadAccounts(Bank arr[], int& size);
    friend void saveAccounts(Bank arr[], int size);
    friend int searchAccount(Bank arr[], int size, int id);
    friend int searchAccountByPhone(Bank arr[], int size, string phoneNum);
    friend bool validatePIN(const Bank& obj);
    friend void updatePIN(Bank& obj);
    friend void updateAddress(Bank& obj);
    friend void updatePhone(Bank& obj);

    friend void transferFunds(Bank arr[], int size, int senderID);
    friend void applyInterest(Bank arr[], int size, float rate);
    friend void closeAccount(Bank arr[], int& size, int id);
    friend void showAll(Bank arr[], int size);

    static void menu();

    Bank& operator=(const Bank& other);

    bool operator==(const Bank& other) const;
    bool operator!=(const Bank& other) const;
    bool operator<(const Bank& other)  const;
    bool operator>(const Bank& other)  const;
    bool operator<=(const Bank& other) const;
    bool operator>=(const Bank& other) const;

    Bank operator+(float x) const;
    Bank operator-(float x) const;
    Bank operator*(float x) const;
    Bank operator/(float x) const;
    Bank operator%(int x) const;

    Bank& operator++();
    Bank operator++(int);
    Bank& operator--();
    Bank operator--(int);

    bool operator&&(const Bank& other) const;
    bool operator||(const Bank& other) const;
};

#endif
