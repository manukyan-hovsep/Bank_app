#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <windows.h>   // հայերեն տառերի համար
using namespace std;

// 1. Հաշիվ
class Account {
private:
    string number;
    int balance;

public:
    Account(string n, int b) {
        number = n;
        balance = b;
    }

    void deposit(int sum) {
        if (sum <= 0) throw runtime_error("Գումարը պետք է դրական լինի");
        balance += sum;
    }

    void withdraw(int sum) {
        if (sum <= 0) throw runtime_error("Գումարը պետք է դրական լինի");
        if (sum > balance) throw runtime_error("Գումարը չի հերիքում");
        balance -= sum;
    }

    string getNumber() { return number; }
    int getBalance() { return balance; }
};

// 2. Հաճախորդ
class Owner {
private:
    string name;
    string passport;
    Account account;

public:
    Owner(string n, string p, Account a) : account(a) {
        name = n;
        passport = p;
    }

    bool check(string n, string p) {
        return n == name && p == passport;
    }

    string getName() { return name; }
    Account& getAccount() { return account; }

    void print() {
        cout << endl;
        cout << "================================" << endl;
        cout << "  Անուն:     " << name << endl;
        cout << "  Հաշիվ:     " << account.getNumber() << endl;
        cout << "  Մնացորդ:   " << account.getBalance() << " դրամ" << endl;
        cout << "================================" << endl;
    }
};

// 3. Բանկ
class Bank {
private:
    vector<Owner> owners;

public:
    void add(Owner o) { owners.push_back(o); }

    // Մուտք
    Owner& login(string n, string p) {
        for (Owner& o : owners) {
            if (o.check(n, p)) return o;
        }
        throw runtime_error("Անունը կամ անձնագիրը սխալ է");
    }

    // Փոխանցում
    void transfer(Owner& from, string number, int sum) {
        for (Owner& to : owners) {
            if (to.getAccount().getNumber() == number) {
                from.getAccount().withdraw(sum);
                to.getAccount().deposit(sum);

                cout << endl;
                cout << "  Փոխանցվեց: " << sum << " դրամ" << endl;
                cout << "  Ստացող:    " << to.getName() << endl;
                cout << "  Ստացողի մնացորդը դարձավ: " << to.getAccount().getBalance() << " դրամ" << endl;
                return;
            }
        }
        throw runtime_error("Հաշիվը չի գտնվել");
    }
};

// Մենյու
void showMenu() {
    cout << endl;
    cout << "  1 - Մուտքագրում" << endl;
    cout << "  2 - Կանխիկացում" << endl;
    cout << "  3 - Փոխանցում" << endl;
    cout << "  0 - Ելք" << endl;
    cout << endl;
    cout << "  Ընտրեք: ";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);   // տերմինալը ցույց տա հայերեն

    Bank bank;
    bank.add(Owner("Neo", "AB123", Account("00321", 10000)));
    bank.add(Owner("Bond", "AC456", Account("00322", 50000)));
    bank.add(Owner("Lucifer", "666", Account("666", 666)));

    string n, p, number;
    int choice, sum;

    cout << "================================" << endl;
    cout << "         ԲԱՐԻ ԳԱԼՈՒՍՏ" << endl;
    cout << "================================" << endl;
    cout << "  Անուն: ";
    getline(cin, n);
    cout << "  Անձնագիր: ";
    getline(cin, p);

    try {
        Owner& me = bank.login(n, p);
        me.print();

        while (cin) {      // աշխատում է, մինչև ընտրեն 0
            showMenu();
            cin >> choice;
            if (choice == 0) break;
            cout << "  Գումար: ";
            cin >> sum;

            try {
                if (choice == 1) me.getAccount().deposit(sum);
                if (choice == 2) me.getAccount().withdraw(sum);
                if (choice == 3) {
                    cout << "  Ստացողի հաշիվ: ";
                    cin >> number;
                    bank.transfer(me, number, sum);
                }
            } catch (const exception& e) {
                cout << endl << "  !!! ՍԽԱԼ: " << e.what() << endl;
            }
            me.print();
        }
    } catch (const exception& e) {
        cout << endl << "  !!! ՍԽԱԼ: " << e.what() << endl;
    }
    return 0;
}
