#include <iostream>
#include <list>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

struct User {
    int id;
    string surname;
};

class HashTable {
private:
    int tableSize;
    vector<list<User>> table;

    int hashFunction(int key) const {
        return key % tableSize;
    }

public:
    HashTable(int size) {
        tableSize = size > 0 ? size : 1;
        table.resize(tableSize);
    }

    void insertUser(int id, const string& surname) {
        int index = hashFunction(id);
        for (auto& user : table[index]) {
            if (user.id == id) {
                cout << "Користувач з таким ID вже існує\n";
                return;
            }
        }
        table[index].push_back({ id, surname });
        cout << "Користувача додано успішно\n";
    }

    void findUser(int id) const {
        int index = hashFunction(id);
        for (const auto& user : table[index]) {
            if (user.id == id) {
                cout << "Користувача знайдено: ID = " << user.id << ", Прізвище = " << user.surname << "\n";
                return;
            }
        }
        cout << "Користувача з таким ID не існує\n";
    }

    void deleteUser(int id) {
        int index = hashFunction(id);
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (it->id == id) {
                table[index].erase(it);
                cout << "Користувача успішно видалено\n";
                return;
            }
        }
        cout << "Користувача з таким ID не існує\n";
    }

    void displayTable() const {
        cout << "\nХеш-таблиця:\n";
        for (int i = 0; i < tableSize; ++i) {
            cout << i << ": ";
            for (const auto& user : table[i]) {
                cout << "{" << user.id << ", " << user.surname << "} -> ";
            }
            cout << "NULL\n";
        }
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "ukr");

    int size;
    cout << "Введіть розмір хеш-таблиці: ";
    cin >> size;

    HashTable ht(size);

    int choice;
    do {
        cout << "\nМеню хеш-таблиці\n";
        cout << "1. Додати користувача\n";
        cout << "2. Знайти користувача\n";
        cout << "3. Видалити користувача\n";
        cout << "4. Переглянути таблицю\n";
        cout << "0. Вийти\n";
        cout << "Вибір: ";
        cin >> choice;

        int id;
        string surname;

        switch (choice) {
        case 1:
            cout << "Введіть ID: ";
            cin >> id;
            cout << "Введіть прізвище: ";
            cin >> surname;
            ht.insertUser(id, surname);
            break;
        case 2:
            cout << "Введіть ID для пошуку: ";
            cin >> id;
            ht.findUser(id);
            break;
        case 3:
            cout << "Введіть ID для видалення: ";
            cin >> id;
            ht.deleteUser(id);
            break;
        case 4:
            ht.displayTable();
            break;
        case 0:
            cout << "Кінець\n";
            break;
        default:
            cout << "Неправильний вибір\n";
        }
    } while (choice != 0);

    return 0;
}
