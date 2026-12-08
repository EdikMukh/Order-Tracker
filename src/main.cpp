#include <iostream>
#include <windows.h>
#include <string>
#include <fstream>
#include <vector>
#include <direct.h>
#include "./utils/file_utils.h"
#include "./ui/handlers/add_order.h"
#include "ui/OrderControler.h"

using namespace std;

bool append_to_file(string path, string text);

// ---------- Обгортки для пунктів меню ----------

void seeOneOrder(OrderController& controller) {
    controller.find_order();
}

void updateOrder() { cout << "update order;\n"; }
void deleteOrder() { cout << "delete order;\n"; }
void createOrder() { cout << "create order;\n"; }
void exit_app()    { cout << "exit;\n"; }

// ---------- Головне меню ----------

void main_menu(OrderController& controller) {
    int choice = -1;

    do {
        cout << "--------------------\n";
        cout << "========MENU========\n";
        cout << "1. Додати замовлення;\n";
        cout << "2. Переглянути усі замовлення;\n";
        cout << "3. Переглянути одне замовлення;\n";
        cout << "4. Редагувати замовлення;\n";
        cout << "5. Видалити замовлення;\n";
        cout << "6. Сформувати звіт;\n";
        cout << "0. Вихід.\n";
        cout << "--------------------\n";
        cout << "Зробіть свій вибір: ";

        string input;
        cin >> input;

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Введіть число!\n";
            choice = -1;
            continue; // повертаємось до меню
        }

        switch (choice) {
            case 1:
                add_order();
                break;
            case 2:
                controller.show_orders();
                break;
            case 3:
                seeOneOrder(controller);   // → controller.find_order();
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

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    _mkdir("data");

    OrderController controller;
    main_menu(controller);

    return 0;
}