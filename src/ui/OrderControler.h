#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include "../services/OrderManager.h"
#include "../services/ProductManager.h"
#include "../services/UserManager.h"

using namespace std;

class OrderController {
private:
    OrderManager order_mgr;
    UserManager user_mgr;
    ProductManager prod_mgr;

public:
    // 1. Створити замовлення (перевіряє юзера і товар)
    void create_order() {
        int u_id, p_id;
        cout << "ID клієнта: "; cin >> u_id;
        // !-це оператор логічного заперечення
        if (!user_mgr.find_by_id(u_id)) { 
            cout << "Клієнта не знайдено!\n"; return; 
        }

        cout << "ID товару: "; cin >> p_id;
        Product* p = prod_mgr.find_by_id(p_id);
        // || - це оператор логічного "АБО"
        if (!p || p->quantity <= 0) { 
            cout << "Товару немає!\n"; return; 
        }

        // Створюємо замовлення (спрощено, без кошика)
        order_mgr.add_order(user_mgr.find_by_id(u_id)->user_name, u_id, 
                    user_mgr.find_by_id(u_id)->phones[0],
                    user_mgr.find_by_id(u_id)->address, 
                    {}, 0, "", p->price); // Зберігає у файл
        p->quantity--;              // Зменшуємо запас
        prod_mgr.save_to_file();    // Зберігаємо зміни товару
        
        cout << "Успішно створено!\n";
    }

    // 2. Перегляд усіх замовлень (назва за ТЗ)
    void view_all_orders() {
        vector<Order>& list = order_mgr.get_all_orders();
        // Перевіряємо, чи список не порожній
        if (list.empty()) {
            cout << "Список замовлень порожній.\n";
            return;
        }
        // Заголовки таблиці
        cout << left
             << setw(10) << "order_id"
             << setw(36) << "user_name"
             << setw(12) << "total"
             << setw(15) << "order_status"
             << setw(20) << "updated_at" << "\n";
        cout << string(93, '-') << "\n";

        // Виводимо кожне замовлення
        for (auto& o : list) {
            // Дата останньої зміни (заглушка, поки немає поля updated_at)
            string updated_at = "—";

            cout << left
                 << setw(10) << o.order_id
                 << setw(36) << o.customer_name
                 //<< setw(12) << fixed << setprecision(2) << o.total_price
                 << setw(12) << o.total_price
                 << setw(15) << o.status
                 << setw(20) << updated_at << "\n";
        }
    }

    // 5. Пошук замовлення за id
void find_order() {
    int id;
    cout << "Введіть id замовлення: ";
    cin >> id;

    Order* o = order_mgr.find_by_id(id);
    if (o == nullptr) {
        cout << "Замовлення з id " << id << " не знайдено.\n";
        return;
    }

    // ✅ детальне виведення у табличному форматі
    cout << "\n=== Знайдене замовлення ===\n";

    // --- Основна інформація ---
    cout << left
         << setw(20) << "order_id"        << o->order_id        << "\n"
         << setw(20) << "customer_name"   << o->customer_name   << "\n"
         << setw(20) << "customer_id"     << o->customer_id     << "\n"
         << setw(20) << "phone"           << o->phone           << "\n"
         << setw(20) << "delivery_address"<< o->delivery_address<< "\n"
         << setw(20) << "status"          << o->status          << "\n"
         << setw(20) << "discount"        << o->discount        << "\n"
         << setw(20) << "comment"         << o->comment         << "\n"
         << setw(20) << "created_at"      << o->created_at      << "\n"
         << setw(20) << "updated_at"      << o->updated_at      << "\n"
         << setw(20) << "total_price"     << fixed << setprecision(2)
                                          << o->total_price     << "\n";

    // --- Таблиця товарів ---
    cout << "\n--- Товари у замовленні ---\n";
    if (o->items.empty()) {
        cout << "  (немає товарів)\n";
    } else {
        cout << left
             << setw(12) << "product_id"
             << setw(25) << "name"
             << setw(10) << "price"
             << setw(10) << "quantity"
             << setw(12) << "cost" << "\n";
        cout << string(69, '-') << "\n";

        for (auto& item : o->items) {
            cout << left
                 << setw(12) << item.product_id
                 << setw(25) << item.name
                 << setw(10) << fixed << setprecision(2) << item.price
                 << setw(10) << item.quantity
                 << setw(12) << fixed << setprecision(2) << item.cost
                 << "\n";
        }
    }

    cout << "\n";
}
    };

    // 4. Змінити статус
    void edit_status() {
        int id; cout << "ID замовлення: "; cin >> id;// cin - зчитування даних з клавіатури
        Order* o = order_mgr.find_by_id(id);
        if (o) {
            cout << "Новий статус: "; cin >> o->status;
            order_mgr.save_to_file();
            cout << "Змінено.\n";
        } else cout << "Не знайдено.\n";
    }
