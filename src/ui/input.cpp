#include <string>
#include <iostream>
#include <limits>
#include "input.h"

using namespace std;

int input(const string &str)
{
    cout << endl
         << str;
    do
    {
        string answer;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin >> answer;

        try
        {
            int number = stoi(answer);
            return number;
        }
        catch (...)
        {
            cout << endl
                 << "Дані мають бути числом." << endl
                 << "Спробуйте ще раз: ";
        }
    } while (true);
};
