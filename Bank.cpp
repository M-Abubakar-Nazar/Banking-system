#include "Bank.h"

int Bank::total_accounts = 0;
int Bank::next_id = 1;
int Bank::total_deposit = 0;
int Bank::total_withdraw = 0;
float Bank::final_Amount = 0.0;

Bank& Bank::operator=(const Bank& other)
{
    if (this != &other)
    {
        name = other.name;
        address = other.address;
        cnic = other.cnic;
        phone = other.phone;
        pin = other.pin;
        id = other.id;
        balance = other.balance;
    }
    return *this;
}

bool Bank::operator==(const Bank& other) const { return balance == other.balance; }
bool Bank::operator!=(const Bank& other) const { return balance != other.balance; }
bool Bank::operator<(const Bank& other)  const { return balance < other.balance; }
bool Bank::operator>(const Bank& other)  const { return balance > other.balance; }
bool Bank::operator<=(const Bank& other) const { return balance <= other.balance; }
bool Bank::operator>=(const Bank& other) const { return balance >= other.balance; }

Bank Bank::operator+(float x) const
{
    Bank temp = *this;
    temp.balance += x;
    return temp;
}

Bank Bank::operator-(float x) const
{
    Bank temp = *this;
    temp.balance -= x;
    return temp;
}

Bank Bank::operator*(float x) const
{
    Bank temp = *this;
    temp.balance *= x;
    return temp;
}

Bank Bank::operator/(float x) const
{
    Bank temp = *this;
    if (x != 0) temp.balance /= x;
    return temp;
}

Bank Bank::operator%(int x) const
{
    Bank temp = *this;
    if (x != 0) temp.balance = (int)temp.balance % x;
    return temp;
}

Bank& Bank::operator++()
{
    balance += 1;
    return *this;
}

Bank Bank::operator++(int)
{
    Bank temp = *this;
    balance += 1;
    return temp;
}

Bank& Bank::operator--()
{
    balance -= 1;
    return *this;
}

Bank Bank::operator--(int)
{
    Bank temp = *this;
    balance -= 1;
    return temp;
}

bool Bank::operator&&(const Bank& other) const
{
    return (balance > 0) && (other.balance > 0);
}

bool Bank::operator||(const Bank& other) const
{
    return (balance > 0) || (other.balance > 0);
}

void createAccount(Bank& obj)
{
    do
    {
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, obj.name);

        bool valid = true;
        if (obj.name.empty())
            valid = false;

        for (int i = 0; i < obj.name.length(); i++)
            if (isdigit(obj.name[i]))
                valid = false;

        if (valid)
            break;
        cout << "Invalid name ! Kindly Try again" << endl;

    } while (true);

    do
    {
        cout << "Enter address: ";
        cin.ignore();
        getline(cin, obj.address);

        bool valid = true;
        if (obj.address.empty())
            valid = false;

        if (valid)
            break;
        cout << "Address cannot be empty. Try again.\n";
    } while (true);

    do
    {
        cout << "Enter CNIC (13 digits): ";
        cin >> obj.cnic;

        bool valid = true;
        if (obj.cnic.length() != 13)
            valid = false;

        for (int i = 0; i < obj.cnic.length(); i++)
            if (!isdigit(obj.cnic[i]))
                valid = false;

        if (valid)
            break;
        cout << "Invalid CNIC. Try again.\n";
    } while (true);

    do
    {
        cout << "Enter phone number (11 digits): ";
        cin >> obj.phone;

        bool valid = true;
        if (obj.phone.length() != 11)
            valid = false;

        for (int i = 0; i < obj.phone.length(); i++)
            if (!isdigit(obj.phone[i]))
                valid = false;

        if (valid)
            break;
        cout << "Invalid phone number !Try again" << endl;
    } while (true);

    do
    {
        cout << "Set 4-digit PIN: ";
        cin >> obj.pin;

        bool valid = true;
        if (obj.pin.length() != 4)
            valid = false;

        for (int i = 0; i < obj.pin.length(); i++)
            if (!isdigit(obj.pin[i]))
                valid = false;

        if (valid)
            break;
        cout << "PIN must be exactly 4 digits.\n";
    } while (true);

    obj.id = Bank::next_id++;
    obj.balance = obj.Each_Amount;
    Bank::total_accounts++;
    Bank::final_Amount += obj.Each_Amount;

    cout << "Account created successfully. Your ID is: " << obj.id << "\n";
}

void updateAddress(Bank& obj)
{
    if (!validatePIN(obj))
        return;

    cout << "Enter New Address: ";
    cin.ignore();
    getline(cin, obj.address);

    if (obj.address.empty())
        cout << "Address cannot be empty. Update failed.\n";
    else
        cout << "Address updated successfully.\n";
}

void updatePhone(Bank& obj)
{
    if (!validatePIN(obj))
        return;

    string newPhone;
    do
    {
        cout << "Enter New Phone (11 digits): ";
        cin >> newPhone;

        bool valid = true;
        if (newPhone.length() != 11)
            valid = false;
        for (int i = 0; i < newPhone.length(); i++)
            if (!isdigit(newPhone[i]))
                valid = false;
        if (valid)
            break;

        cout << "Invalid phone number. Try again.\n";
    } while (true);

    obj.phone = newPhone;
    cout << "Phone number updated successfully.\n";
}

bool validatePIN(const Bank& obj)
{
    string p;
    cout << "Enter current 4-digit PIN to verify: ";
    cin >> p;

    if (p == obj.pin)
        return true;

    cout << "Incorrect PIN! Access Denied.\n";
    return false;
}

void updatePIN(Bank& obj)
{
    if (!validatePIN(obj))
        return;

    string newPin;
    do
    {
        cout << "Enter New 4-digit PIN: ";
        cin >> newPin;

        bool valid = true;
        if (newPin.length() != 4)
            valid = false;

        for (int i = 0; i < newPin.length(); i++)
            if (!isdigit(newPin[i]))
                valid = false;

        if (valid)
            break;

        cout << "Invalid PIN. Must be 4 digits.\n";
    } while (true);

    obj.pin = newPin;
    cout << "PIN updated successfully.\n";
}

void deposit(Bank& obj, float amt)
{
    if (amt <= 0)
    {
        cout << "Invalid amount.\n";
        return;
    }
    obj.balance += amt;
    Bank::final_Amount += amt;
    Bank::total_deposit += 1;
    cout << "Deposit successful New balance: " << obj.balance << "\n";
}

void withdraw(Bank& obj, float amt)
{
    if (amt <= 0)
    {
        cout << "Invalid amount.\n";
        return;
    }
    if (obj.balance < amt)
    {
        cout << "Insufficient balance.\n";
        return;
    }

    obj.balance -= amt;
    Bank::final_Amount -= amt;
    Bank::total_withdraw += 1;
    cout << "Withdraw successful. New balance: " << obj.balance << "\n";
}

void show(const Bank& obj)
{
    cout << "\n";
    cout << "ID: " << obj.id << "\n";
    cout << "Name: " << obj.name << "\n";
    cout << "Address: " << obj.address << "\n";
    cout << "CNIC: " << obj.cnic << "\n";
    cout << "Phone: " << obj.phone << "\n";
    cout << "Balance: " << obj.balance << "\n";
    cout << "\n";
}

void loadAccounts(Bank arr[], int& size)
{
    ifstream ifs("accounts.txt");
    if (!ifs)
    {
        size = 0;
        return;
    }

    size = 0;
    Bank::final_Amount = 0.0;

    while (true)
    {
        int id;
        ifs >> id;
        if (!ifs)
            break;

        ifs.ignore();
        getline(ifs, arr[size].name);
        getline(ifs, arr[size].address);
        ifs >> arr[size].cnic;
        ifs >> arr[size].phone;
        ifs >> arr[size].pin;
        ifs >> arr[size].balance;
        ifs.ignore();

        arr[size].id = id;
        Bank::final_Amount += arr[size].balance;
        size++;

        if (size >= 100)
            break;
    }

    if (size > 0)
        Bank::next_id = arr[size - 1].id + 1;
    else
        Bank::next_id = 1;

    Bank::total_accounts = size;
}

void saveAccounts(Bank arr[], int size)
{
    ofstream ofs("accounts.txt");
    if (!ofs)
    {
        cout << "Error saving file.\n";
        return;
    }

    for (int i = 0; i < size; i++)
    {
        ofs << arr[i].id << "\n";
        ofs << arr[i].name << "\n";
        ofs << arr[i].address << "\n";
        ofs << arr[i].cnic << "\n";
        ofs << arr[i].phone << "\n";
        ofs << arr[i].pin << "\n";
        ofs << arr[i].balance << "\n";
    }
    cout << "All accounts saved.\n";
}

int searchAccount(Bank arr[], int size, int id)
{
    for (int i = 0; i < size; i++)
        if (arr[i].id == id)
            return i;
    return -1;
}

int searchAccountByPhone(Bank arr[], int size, string phoneNum)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i].phone == phoneNum)
        {
            cout << "Account Found\n";
            show(arr[i]);
            return i;
        }
    }
    cout << "No account found with this phone number\n";
    return -1;
}

void transferFunds(Bank arr[], int size, int senderID)
{
    int senderIdx = searchAccount(arr, size, senderID);
    if (senderIdx == -1)
    {
        cout << "Sender account not found\n";
        return;
    }
    if (!validatePIN(arr[senderIdx]))
        return;

    int receiverID;
    cout << "Enter Receiver Account ID: ";
    cin >> receiverID;

    int receiverIdx = searchAccount(arr, size, receiverID);
    if (receiverIdx == -1)
    {
        cout << "Receiver account not found\n";
        return;
    }

    if (senderID == receiverID)
    {
        cout << "Cannot transfer to self\n";
        return;
    }

    float amount;
    cout << "Enter amount to transfer: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount\n";
        return;
    }
    if (arr[senderIdx].balance < amount)
    {
        cout << "Insufficient balance\n";
        return;
    }

    arr[senderIdx].balance -= amount;
    arr[receiverIdx].balance += amount;

    Bank::total_withdraw++;
    Bank::total_deposit++;

    cout << "Transfer Successful! Sender New Balance: " << arr[senderIdx].balance << "\n";
}

void applyInterest(Bank arr[], int size, float rate)
{
    for (int i = 0; i < size; i++)
    {
        float interest = arr[i].balance * (rate / 100.0);
        arr[i].balance += interest;
        Bank::final_Amount += interest;
    }
    cout << "Interest applied.\n";
}

void closeAccount(Bank arr[], int& size, int id)
{
    int indx = searchAccount(arr, size, id);
    if (indx == -1)
    {
        cout << "Account not found.\n";
        return;
    }

    Bank::final_Amount -= arr[indx].balance;

    for (int i = indx; i < size - 1; i++)
    {
        arr[i].name = arr[i + 1].name;
        arr[i].address = arr[i + 1].address;
        arr[i].cnic = arr[i + 1].cnic;
        arr[i].phone = arr[i + 1].phone;
        arr[i].pin = arr[i + 1].pin;
        arr[i].id = arr[i + 1].id;
        arr[i].balance = arr[i + 1].balance;
    }

    size--;
    Bank::total_accounts = size;

    cout << "Account closed.\n";
}

void showAll(Bank arr[], int size)
{
    for (int i = 0; i < size; i++)
        show(arr[i]);

    cout << "Bank Summary:\n";
    cout << "Total Accounts: " << Bank::total_accounts << "\n";
    cout << "Total Deposits: " << Bank::total_deposit << "\n";
    cout << "Total Withdraws: " << Bank::total_withdraw << "\n";
    cout << "Total Money in Bank: " << Bank::final_Amount << "\n";
}

void Bank::menu()
{
    Bank arr[100];
    int size = 0;
    loadAccounts(arr, size);

    while (true)
    {
        cout << "===== BANK MENU =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer Funds\n";
        cout << "5. Update PIN\n";
        cout << "6. Update Phone\n";
        cout << "7. Update Address\n";
        cout << "8. Apply Interest\n";
        cout << "9. Close Account\n";
        cout << "10. Show All Accounts\n";
        cout << "11. Search by Phone\n";
        cout << "12. Search by ID\n";
        cout << "13. Save & Exit\n";
        cout << "Choice: ";

        int ch;
        cin >> ch;

        if (ch == 1)
        {
            if (size >= 100)
            {
                cout << "Account limit reached.\n";
                continue;
            }
            createAccount(arr[size]);
            size++;
        }
        else if (ch == 2)
        {
            int id; float amt;
            cout << "ID: ";
            cin >> id;

            int indx = searchAccount(arr, size, id);
            if (indx != -1)
            {
                cout << "Amount: ";
                cin >> amt;
                deposit(arr[indx], amt);
            }
            else
                cout << "Account not found.\n";
        }
        else if (ch == 3)
        {
            int id; float amt;
            cout << "ID: ";
            cin >> id;

            int indx = searchAccount(arr, size, id);
            if (indx != -1)
            {
                cout << "Amount: ";
                cin >> amt;
                withdraw(arr[indx], amt);
            }
            else
                cout << "Account not found.\n";
        }
        else if (ch == 4)
        {
            int sid;
            cout << "Enter your (sender) Account ID: ";
            cin >> sid;
            transferFunds(arr, size, sid);
        }
        else if (ch == 5)
        {
            int id;
            cout << "ID: ";
            cin >> id;
            int indx = searchAccount(arr, size, id);
            if (indx != -1)
                updatePIN(arr[indx]);
            else
                cout << "Account not found.\n";
        }
        else if (ch == 6)
        {
            int id;
            cout << "ID: ";
            cin >> id;
            int indx = searchAccount(arr, size, id);
            if (indx != -1)
                updatePhone(arr[indx]);
            else
                cout << "Account not found.\n";
        }
        else if (ch == 7)
        {
            int id;
            cout << "ID: ";
            cin >> id;
            int indx = searchAccount(arr, size, id);
            if (indx != -1)
                updateAddress(arr[indx]);
            else
                cout << "Account not found.\n";
        }
        else if (ch == 8)
        {
            float r;
            cout << "Interest rate (percent): ";
            cin >> r;
            applyInterest(arr, size, r);
        }
        else if (ch == 9)
        {
            int id;
            cout << "ID: ";
            cin >> id;
            closeAccount(arr, size, id);
        }
        else if (ch == 10)
        {
            showAll(arr, size);
        }
        else if (ch == 11)
        {
            string ph;
            cout << "Enter phone number: ";
            cin >> ph;
            searchAccountByPhone(arr, size, ph);
        }
        else if (ch == 12)
        {
            int id;
            cout << "ID: ";
            cin >> id;
            int idx = searchAccount(arr, size, id);
            if (idx != -1)
                show(arr[idx]);
            else
                cout << "Account not found.\n";
        }
        else if (ch == 13)
        {
            saveAccounts(arr, size);
            break;
        }
        else
            cout << "Invalid choice.\n";
    }
}
