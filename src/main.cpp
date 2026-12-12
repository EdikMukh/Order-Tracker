#include <iostream>
#include <windows.h>
#include <string>
#include <fstream>
#include <vector>
#include <direct.h>
#include "./utils/file_utils.h"
#include "./ui/handlers/add_order.h"
#include "./ui/show_menu.h"
#include "ui/OrderControler.h"
#include "./domain/enums/ShowMode.h"
#include "./domain/enums/SortField.h"
#include "./domain/enums/SortDirection.h"
#include "./domain/enums/FilterField.h"

using namespace std;

bool append_to_file(string path, string text);

void show_orders(OrderController &controller)
{
    vector<string> submenu_mode = {"1. Звичайний режим;", "2. Сортування;", "3. Фільтр;", "0. Повернутись до попереднього меню."};
    vector<string> submenu_sort = {"1. За іменем клієнтів;", "2. За датою створення;", "3. За сумою замовлення;", "0. Скасувати сортування."};
    vector<string> submenu_sort_direction = {"1. За спаданнням;", "2. За зростанням; ", "0. Скасувати фільтр."};

    vector<string> submenu_filter = {"1. За статусом;", "2. За ім'ям клієнта;", "3. За діапазоном дати створення замовлення."};

    int show_mode = show_menu("", submenu_mode);
    if (show_mode == 0)
        return;

    ShowMode mode = static_cast<ShowMode>(show_mode);
    SortField s_field = SortField::none;
    SortDirection direction = SortDirection::none;
    FilterField f_field = FilterField::none;

    if (mode == ShowMode::sort)
    {
        int sort_field = show_menu("", submenu_sort);
        s_field = static_cast<SortField>(sort_field);

        if (s_field != SortField::none)
        {
            int sort_direction = show_menu("", submenu_sort_direction);
            direction = static_cast<SortDirection>(sort_direction);
        };
    };

    if (mode == ShowMode::filter)
    {
        int filter_field = show_menu("", submenu_filter);
        f_field = static_cast<FilterField>(filter_field);
    };

    controller.show_orders(mode, s_field, direction, f_field);
};
void updateOrder() { cout << "update order;\n"; }
void deleteOrder() { cout << "delete order;\n"; }
void createOrder() { cout << "create order;\n"; }
void exit_app() { cout << "exit\n"; }

// ---------- Головне меню ----------

void main_menu(OrderController &controller)
{
    int choice = -1;

    do
    {
        cout << endl;
        cout << "===========MENU===========\n";
        cout << "1. Додати замовлення;\n";
        cout << "2. Переглянути усі замовлення;\n";
        cout << "3. Переглянути одне замовлення;\n";
        cout << "4. Редагувати замовлення;\n";
        cout << "5. Видалити замовлення;\n";
        cout << "6. Сформувати звіт;\n";
        cout << "0. Вихід.\n";
        cout << "--------------------------\n";
        cout << "Ваш вибір: ";

        string input;
        cin >> input;

        try
        {
            choice = stoi(input);
        }
        catch (...)
        {
            cout << "Введіть число!\n";
            choice = -1;
            continue; // повертаємось до меню
        }

        switch (choice)
        {
        case 1:
            controller.create_order();
            break;
        case 2:
            show_orders(controller);
            break;
        case 3:
            controller.find_order(); // → controller.find_order();
            break;
        case 4:
            updateOrder();
            break;
        case 5:
            deleteOrder();
            break;
        case 6:
            createOrder();
            break;
        case 0:
            exit_app();
            break;
        default:
            cout << "Неправильний вибір. Спробуйте ще раз.\n";
            break;
        }

    } while (choice != 0);
}

// ---------- Точка входу ----------

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    _mkdir("data");

    OrderController controller;
    main_menu(controller);

    return 0;
}