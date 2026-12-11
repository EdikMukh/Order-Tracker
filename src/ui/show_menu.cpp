#include <iostream>
#include <vector>
#include "show_menu.h"

using namespace std;

int show_menu(const string &header, const vector<string> &items)
{
    int choice = -1;
    cout << endl
         << string(8, '-') << header << string(8, '-');

    // Відображаємо меню
    for (const string &item : items)
    {
        cout << endl
             << item;
    };

    // Реалізуємо безпечний ввід даних
    string input;
    do
    {
        cout << endl
             << "Ваш вибір: ";
        cin >> input;
        try
        {
            choice = stoi(input);
            if (!(choice > -1 && choice < items.size()))
            {
                cout << endl
                     << "Введіть число від 1 до " << items.size() - 1 << " або 0";
            }
        }
        catch (...)
        {
            cout << endl
                 << "Ваш вибір має бути числом";
        }
    } while (!(choice > -1 && choice < items.size()));
    cout << endl;
    return choice;
};