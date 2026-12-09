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

// ---------- Функції-заглушки (якщо потрібні) ----------
void deleteOrder() { cout << "delete order;\n"; }
void createOrder() { cout << "create order;\n"; }
void exit_app()    { cout << "exit;\n"; }

// ---------- Підменю редагування ----------
void edit_menu(OrderController& controller) {
    int choice = -1;
    do {
        cout << "\n--- РЕДАГУВАННЯ ЗАМОВЛЕННЯ ---\n";
        cout << "1. Змінити статус\n";
        cout << "2. Змінити коментар\n";
        cout << "3. Змінити знижку\n";
        cout << "4. Змінити адресу доставки\n";
        cout << "0. Назад\n";
        cout << "Зробіть свій вибір: ";

        string input;
        cin >> input;
        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Введіть число!\n";
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: controller.edit_status(); break;
            case 2: controller.edit_comment(); break;
            case 3: controller.edit_discount(); break;
            case 4: controller.edit_address(); break;
            case 0: break;
            default: cout << "Неправильний вибір.\n"; break;
        }
    } while (choice != 0);
}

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
            continue;
        }

        switch (choice) {
            case 1:
                controller.create_order();
                break;
            case 2:
                controller.show_orders();
                break;
            case 3:
                controller.find_order();
                break;
            case 4:
                edit_menu(controller); // <--- ВИПРАВЛЕНО: виклик підменю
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