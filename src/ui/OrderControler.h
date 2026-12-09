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

using namespace std;


class OrderController {
static int string_to_int(string& str){
   int result = - 1;
    try
    {
        result = stoi(str);
    }
    catch(...)
    {
        cout<<"Помилка введення даних"<<endl;
    }
    return result;
}
private:
    OrderManager order_mgr;
    UserManager user_mgr;
    ProductManager prod_mgr;

public:
    // 1. Створити замовлення (перевіряє юзера і товар)
    void create_order() {
        string str;
        int u_id, p_id;
        cout << "ID клієнта: "; 
        cin >> str;
        do{
             u_id =  string_to_int(str);
        }while(u_id < 0);
        Customer* customer= user_mgr.find_by_id(u_id);
        if (!customer) {
            cout << "Клієнта не знайдено!\n";
            return;
        }
        vector<OrderItem>items;
        bool is_add_item = true;
        do{
         cout << "ID товару: "; 
        cin >> str;
        do{
        p_id = string_to_int(str);
        }while (p_id < 0);
        
        Product* p = prod_mgr.find_by_id(p_id);
        if (!p) {
            cout << "Товару немає!\n";
            continue;
        }
        int quantity;
        cout<< "Введіть кількість ";
        cin >> quantity;
        try
        {
            OrderItem order_item(p, quantity);
            items.push_back(order_item);
        }
        catch(...)
        {
            cout<< "не вдалось створити пункт замовлення"<<endl;
        };
        
        OrderItem order_item(p, quantity);
        string add_more;
        cout << "Чи додати новий товар(y/n)? "<<endl;
        cin >> add_more;
        if(add_more != "y"){
            is_add_item = false;
        }
        p->quantity--;
        }while (is_add_item);

        order_mgr.add_order(customer->user_name, u_id,
                            customer->phones.empty() ? "" : customer->phones[0],
                            customer->address,
                            items, 0, "");
        
        prod_mgr.save_to_file();

        cout << "Успішно створено!\n";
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
            // total_price зберігається в копійках (int) → ділимо на 100.0
            ostringstream total_ss;
            total_ss << fixed << setprecision(2)
                     << (o.total_price / 100.0);

            string updated_at = data_to_string(o.updated_at);

            cout << left
                 << setw(10) << o.order_id
                 << setw(36) << o.customer_name
                 << setw(12) << total_ss.str()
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

        string created = data_to_string(o->created_at);
        string updated = data_to_string(o->updated_at);

        cout << "\n=== Знайдене замовлення ===\n";
        cout << left
             << setw(20) << "order_id"         << o->order_id         << "\n"
             << setw(20) << "customer_name"    << o->customer_name    << "\n"
             << setw(20) << "customer_id"      << o->customer_id      << "\n"
             << setw(20) << "phone"            << o->phone            << "\n"
             << setw(20) << "delivery_address" << o->delivery_address << "\n"
             << setw(20) << "status"           << o->status           << "\n"
             << setw(20) << "discount"         << o->discount         << "\n"
             << setw(20) << "comment"          << o->comment          << "\n"
             << setw(20) << "created_at"       << created             << "\n"
             << setw(20) << "updated_at"       << updated             << "\n";

        // total_price у копійках → показуємо у гривнях
        cout << setw(20) << "total_price"
             << fixed << setprecision(2)
             << (o->total_price / 100.0) << "\n";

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
                // price та cost також у копійках
                ostringstream price_ss;
                price_ss << fixed << setprecision(2) << (item.price / 100.0);

                ostringstream cost_ss;
                cost_ss << fixed << setprecision(2) << (item.cost / 100.0);

                cout << left
                     << setw(12) << item.product_id
                     << setw(25) << item.name
                     << setw(10) << price_ss.str()
                     << setw(10) << item.quantity
                     << setw(12) << cost_ss.str()
                     << "\n";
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

        cout << "Новий статус: ";
        cin >> o->status;
        order_mgr.save_to_file();
        cout << "Змінено.\n";
    }
};