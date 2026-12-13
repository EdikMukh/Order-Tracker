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

using namespace std;

void show_orders(OrderController &controller)
{
    vector<string> submenu_mode = {"1. Звичайний режим;", "2. Сортування;", "3. Фільтр;", "0. Повернутись до попереднього меню."};
    vector<string> submenu_sort_field = {"1. За іменем клієнтів;", "2. За датою створення;", "3. За сумою замовлення;", "0. Скасувати сортування."};
    vector<string> submenu_sort_direction = {"1. За спаданнням;", "2. За зростанням;"};

    int show_mode = show_menu("", submenu_mode);
    if (show_mode == 0)
        return;

    ShowMode mode = static_cast<ShowMode>(show_mode);
    SortField field = SortField::none;
    SortDirection direction = SortDirection::none;

    if (mode == ShowMode::sort)
    {
        int sort_field = show_menu("", submenu_sort_field);
        field = static_cast<SortField>(sort_field);

        if (field != SortField::none)
        {
            int sort_direction = show_menu("", submenu_sort_direction);
            direction = static_cast<SortDirection>(sort_direction);
        };
    };

    controller.show_orders(mode, field, direction);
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
        cout << "7. Зберегти дані;\n";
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
            continue;
        }

        // Використання утиліти append_to_file з utils/file_utils
        append_to_file("data/log.txt", "menu choice: " + to_string(choice));

        switch (choice)
        {
        case 1:
            controller.create_order();
            break;
        case 2:
            show_orders(controller);
            break;
        case 3:
            controller.find_order();
            break;
        case 4:
            controller.edit_menu();
            break;
        case 5:
            deleteOrder();
            break;
        case 6:
            createOrder();
            break;
        case 7:
            controller.save_all_data();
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