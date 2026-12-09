#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>
#include "../utils/data_utills.h"
#include "../services/OrderManager.h"
#include "../services/ProductManager.h"
#include "../services/UserManager.h"
#include "../domain/Customer.h"
#include "../domain/OrderStatus.h"

using namespace std;

class OrderController {
    static int string_to_int(string& str) {
        int result = -1;
        try {
            result = stoi(str);
        }
        catch (...) {
            cout << "Помилка введення даних" << endl;
        }
        return result;
    }

private:
    OrderManager order_mgr;
    UserManager user_mgr;
    ProductManager prod_mgr;

public:
    // 1. Створити замовлення
    void create_order() {
        string str;
        int u_id;

        cout << "ID клієнта: ";
        cin >> str;
        do {
            u_id = string_to_int(str);
            if (u_id < 0) {
                cout << "Некоректний ID, спробуйте ще раз: ";
                cin >> str;
            }
        } while (u_id < 0);

        Customer* customer = user_mgr.find_by_id(u_id);
        if (!customer) {
            cout << "Клієнта не знайдено!\n";
            return;
        }

        string phone;
        if (customer->phones.empty()) {
            phone = "";
        }
        else if (customer->phones.size() == 1) {
            phone = customer->phones[0];
            cout << "Автоматично обрано телефон: " << phone << "\n";
        }
        else {
            cout << "Доступні телефони клієнта:\n";
            for (size_t i = 0; i < customer->phones.size(); ++i) {
                cout << "  " << (i + 1) << ") " << customer->phones[i] << "\n";
            }
            int choice = -1;
            do {
                cout << "Оберіть телефон (1-" << customer->phones.size() << "): ";
                cin >> str;
                choice = string_to_int(str);
            } while (choice < 1 || choice > static_cast<int>(customer->phones.size()));
            phone = customer->phones[choice - 1];
        }

        cout << "\n--- ДОСТУПНІ ТОВАРИ ---\n";
        prod_mgr.show_all_products();
        cout << "-----------------------\n\n";

        vector<OrderItem> items;
        long long total_price = 0;
        bool is_add_item = true;

        do {
            cout << "ID товару (0 - завершити): ";
            cin >> str;
            int p_id;
            do {
                p_id = string_to_int(str);
            } while (p_id < 0);

            if (p_id == 0) break;

            Product* p = prod_mgr.find_by_id(p_id);
            if (!p) {
                cout << "Товару з таким ID немає!\n";
                continue;
            }

            int quantity = 0;
            do {
                cout << "Введіть кількість (доступно: " << p->quantity << "): ";
                cin >> str;
                quantity = string_to_int(str);
                if (quantity <= 0) {
                    cout << "Кількість має бути більшою за 0.\n";
                }
                else if (quantity > p->quantity) {
                    cout << "Недостатньо товару! Доступно: " << p->quantity << "\n";
                    quantity = 0;
                }
            } while (quantity <= 0);

            try {
                OrderItem order_item(p, quantity);
                items.push_back(order_item);
                total_price += static_cast<long long>(order_item.get_cost());
                p->quantity -= quantity;
                cout << "Додано: " << p->name << " x" << quantity << "\n";
            }
            catch (...) {
                cout << "Не вдалось створити пункт замовлення\n";
                continue;
            }

            cout << "Чи додати ще товар (y/n)? ";
            string add_more;
            cin >> add_more;
            if (add_more != "y") is_add_item = false;

        } while (is_add_item);

        if (items.empty()) {
            cout << "Замовлення не створено: не додано жодного товару.\n";
            return;
        }

        order_mgr.add_order(customer->user_name, u_id, phone, customer->address, items, 0, "");
        prod_mgr.save_to_file();
        cout << "Успішно створено замовлення!\n";
    }

    // 2. Короткий список усіх замовлень
    void show_orders() {
        vector<Order>& list = order_mgr.get_all_orders();
        if (list.empty()) {
            cout << "Список замовлень порожній.\n";
            return;
        }

        cout << left
             << setw(10) << "order_id"
             << setw(36) << "user_name"
             << setw(12) << "total"
             << setw(15) << "order_status"
             << setw(20) << "updated_at" << "\n";
        cout << string(93, '-') << "\n";

        for (const auto& o : list) {
            ostringstream total_ss;
            total_ss << fixed << setprecision(2) << (o.total_price / 100.0);
            string updated_at = data_to_string(o.updated_at);

            cout << left
                 << setw(10) << o.order_id
                 << setw(36) << o.customer_name
                 << setw(12) << total_ss.str()
                 << setw(15) << status_to_string(o.status)
                 << setw(20) << updated_at << "\n";
        }
    }

    // 3. Пошук замовлення за id
    void find_order() {
        int id;
        cout << "Введіть id замовлення: ";
        cin >> id;

        Order* o = order_mgr.find_by_id(id);
        if (o == nullptr) {
            cout << "Замовлення з id " << id << " не знайдено.\n";
            return;
        }

        string created = data_to_string(o->created_at);
        string updated = data_to_string(o->updated_at);

        cout << "\n=== Знайдене замовлення ===\n";
        cout << left
             << setw(20) << "order_id"         << o->order_id         << "\n"
             << setw(20) << "customer_name"    << o->customer_name    << "\n"
             << setw(20) << "customer_id"      << o->customer_id      << "\n"
             << setw(20) << "phone"            << o->phone            << "\n"
             << setw(20) << "delivery_address" << o->delivery_address << "\n"
             << setw(20) << "status"           << status_to_string(o->status) << "\n"
             << setw(20) << "discount"         << o->discount         << "\n"
             << setw(20) << "comment"          << o->comment          << "\n"
             << setw(20) << "created_at"       << created             << "\n"
             << setw(20) << "updated_at"       << updated             << "\n";

        cout << setw(20) << "total_price"
             << fixed << setprecision(2) << (o->total_price / 100.0) << "\n";

        cout << "\n--- Товари у замовленні ---\n";
        if (o->items.empty()) {
            cout << "  (немає товарів)\n";
        }
        else {
            cout << left
                 << setw(12) << "product_id"
                 << setw(25) << "name"
                 << setw(10) << "price"
                 << setw(10) << "quantity"
                 << setw(12) << "cost" << "\n";
            cout << string(69, '-') << "\n";

            for (auto& item : o->items) {
                ostringstream price_ss;
                price_ss << fixed << setprecision(2) << (item.price / 100.0);
                ostringstream cost_ss;
                cost_ss << fixed << setprecision(2) << (item.cost / 100.0);

                cout << left
                     << setw(12) << item.product_id
                     << setw(25) << item.name
                     << setw(10) << price_ss.str()
                     << setw(10) << item.quantity
                     << setw(12) << cost_ss.str() << "\n";
            }
        }
        cout << "\n";
    }

    // 4. Змінити статус
    void edit_status() {
        int id;
        cout << "ID замовлення: "; cin >> id;

        Order* o = order_mgr.find_by_id(id);
        if (!o) {
            cout << "Не знайдено.\n";
            return;
        }

        cout << "Поточний статус: " << status_to_string(o->status) << "\n";

        vector<OrderStatus> allowed = o->get_allowed_transitions();
        if (allowed.empty()) {
            cout << "Статус змінити неможливо (кінцевий статус).\n";
            return;
        }

        cout << "Доступні статуси для переходу:\n";
        for (size_t i = 0; i < allowed.size(); ++i) {
            cout << "  " << (i + 1) << ") " << status_to_string(allowed[i]) << "\n";
        }

        string str;
        int choice = -1;
        do {
            cout << "Оберіть новий статус (1-" << allowed.size() << "): ";
            cin >> str;
            choice = string_to_int(str);
            if (choice < 1 || choice > static_cast<int>(allowed.size())) {
                cout << "Невірний вибір.\n";
                choice = -1;
            }
        } while (choice < 0);

        OrderStatus new_status = allowed[choice - 1];

        if (o->change_status(new_status)) {
            order_mgr.save_to_file();
            cout << "Статус успішно змінено на: " << status_to_string(new_status) << "\n";
        }
        else {
            cout << "Помилка: перехід заборонено.\n";
        }
    }

    // 5. Редагувати коментар
    void edit_comment() {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        Order* o = order_mgr.find_by_id(id);
        if (!o) {
            cout << "Замовлення не знайдено.\n";
            return;
        }

        cout << "Поточний коментар: \"" << (o->comment.empty() ? "(порожній)" : o->comment) << "\"\n";
        cout << "Новий коментар: ";
        cin.ignore();
        string new_comment;
        getline(cin, new_comment);

        o->change_comment(new_comment);
        order_mgr.save_to_file();
        cout << "Коментар оновлено.\n";
    }

    // 6. Редагувати знижку
    void edit_discount() {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        Order* o = order_mgr.find_by_id(id);
        if (!o) {
            cout << "Замовлення не знайдено.\n";
            return;
        }

        cout << "Поточна знижка: " << o->discount << " %\n";
        string str;
        int new_discount = -1;
        do {
            cout << "Нова знижка (0-100): ";
            cin >> str;
            new_discount = string_to_int(str);
            if (new_discount < 0 || new_discount > 100) {
                cout << "Знижка має бути в межах 0-100.\n";
                new_discount = -1;
            }
        } while (new_discount < 0);

        o->change_discount(new_discount);
        order_mgr.save_to_file();
        cout << "Знижку оновлено.\n";
    }

    // 7. Редагувати адресу
    void edit_address() {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        Order* o = order_mgr.find_by_id(id);
        if (!o) {
            cout << "Замовлення не знайдено.\n";
            return;
        }

        cout << "Поточна адреса: \"" << (o->delivery_address.empty() ? "(порожня)" : o->delivery_address) << "\"\n";
        cout << "Нова адреса: ";
        cin.ignore();
        string new_address;
        getline(cin, new_address);

        o->change_address(new_address);
        order_mgr.save_to_file();
        cout << "Адресу оновлено.\n";
    }
};