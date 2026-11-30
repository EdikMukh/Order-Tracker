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
        vector<Order> list = order_mgr.get_all_orders();
        // Перевіряємо, чи список не порожній
        if (list.empty()) {
            cout << "Список замовлень порожній.\n";
            return;
        }
        // Заголовки таблиці
        cout << left
             << setw(10) << "order_id"
             << setw(20) << "user_name"
             << setw(12) << "total"
             << setw(15) << "order_status"
             << setw(20) << "updated_at" << "\n";
        cout << string(77, '-') << "\n";

        // Виводимо кожне замовлення
        for (auto& o : list) {
            // Дата останньої зміни (заглушка, поки немає поля updated_at)
            string updated_at = "—";

            cout << left
                 << setw(10) << o.order_id
                 << setw(20) << o.customer_name
                 << setw(12) << fixed << setprecision(2) << o.total_price
                 << setw(15) << o.status
                 << setw(20) << updated_at << "\n";
        }
    }

    // 3. Пошук за ID
    void find_order() {
        int id; cout << "ID замовлення: "; cin >> id;
        Order* o = order_mgr.find_by_id(id);
        if (o) cout << "Знайдено: " << o->customer_name << " (" << o->status << ")\n";//вказівник o вказує на реальний об'єкт у пам'яті.
        else cout << "Не знайдено.\n";
    }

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
};