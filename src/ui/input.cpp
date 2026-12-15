#include <string>
#include <iostream>
#include <limits>
#include "input.h"
#include "../utils/stotime_t.h"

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

time_t input_date(const string &str)
{
    string s_date;
    time_t date;
    // Вводимо дані з клавіатури та претвоврюємо на формат дати time_t
    do
    {
        cout << endl
             << str;
        cin >> s_date;
        try
        {
            date = stotime_t(s_date);
            return date;
        }
        catch (const std::exception &e)
        {
            cout << e.what() << '\n';
        }
    } while (true);
}