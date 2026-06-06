#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

struct Elem {
    Elem* link;
    int info;
};

void push(Elem*& top, int value) {
    Elem* tmp = new Elem;
    tmp->info = value;
    tmp->link = top;
    top = tmp;
}

int pop(Elem*& top) {
    if (top == NULL) return 0;
    Elem* tmp = top->link;
    int value = top->info;
    delete top;
    top = tmp;
    return value;
}

int countElements(Elem* top) {
    int count = 0;
    Elem* current = top;
    while (current != NULL) {
        count++;
        current = current->link;
    }
    return count;
}

void print(Elem* top) {
    Elem* current = top;
    while (current != NULL) {
        cout << setw(4) << current->info;
        current = current->link;
    }
    cout << endl;
}

void clear(Elem*& top) {
    while (top != NULL) {
        pop(top);
    }
}

const int MAX_STACKS = 100;

void createFromFile(Elem* stacks[], int maxStacks, string filename) {
    ifstream file(filename);
    int stackNum, value;
    while (file >> stackNum >> value) {
        if (stackNum >= 0 && stackNum < maxStacks) {
            push(stacks[stackNum], value);
        }
    }
    file.close();
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Elem* stacks[MAX_STACKS] = { NULL };
    string filename;

    cout << "Введіть назву файла: ";
    cin >> filename;

    ofstream outFile(filename);
    outFile << "1 10\n1 20\n2 30\n1 40\n2 50\n5 99\n";
    outFile.close();

    createFromFile(stacks, MAX_STACKS, filename);

    for (int i = 0; i < MAX_STACKS; i++) {
        if (stacks[i] != NULL) {
            cout << "Стек №" << i << " (кількість елементів: " << countElements(stacks[i]) << "): ";
            print(stacks[i]);
        }
    }

    for (int i = 0; i < MAX_STACKS; i++) {
        clear(stacks[i]);
    }

    return 0;
}