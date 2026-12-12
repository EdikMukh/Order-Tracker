#pragma once
#include <string>
#include <vector>
#include <ctime>
#include <sstream>
#include "OrderItem.h"
#include "order_status.h" // підключення enum

using namespace std;

class Order {
public:
    int order_id;
    string customer_name;
    int customer_id;
    string phone;
    string delivery_address;
    OrderStatus status; // <--- Змінено тип
    vector<OrderItem> items;
    int discount;
    string comment;
    time_t created_at;
    time_t updated_at;
    int total_price;

    // Конструктор 1 (для створення)
    Order(int order_id, string customer_name, int customer_id, string phone,
          string delivery_address, vector<OrderItem> items,
          int discount, string comment)
    {
        this->order_id         = order_id;
        this->customer_name    = customer_name;
        this->customer_id      = customer_id;
        this->phone            = phone;
        this->delivery_address = delivery_address;
        this->status           = OrderStatus::created; // <--- За замовчуванням
        this->items            = items;
        this->discount         = discount;
        this->comment          = comment;
        this->created_at       = time(nullptr);
        this->updated_at       = time(nullptr);
        this->total_price      = 0;
        for (auto& item : items) total_price += item.get_cost();
    }

    // Конструктор 2 (для читання з файлу)
    Order(int order_id, string customer_name, int customer_id, string phone,
          string delivery_address, OrderStatus status, vector<OrderItem> items,
          int discount, string comment, time_t created_at, time_t updated_at,
          int total_price)
    {
        this->order_id         = order_id;
        this->customer_name    = customer_name;
        this->customer_id      = customer_id;
        this->phone            = phone;
        this->delivery_address = delivery_address;
        this->status           = status;
        this->items            = items;
        this->discount         = discount;
        this->comment          = comment;
        this->created_at       = created_at;
        this->updated_at       = updated_at;
        this->total_price      = total_price;
    }

    int get_order_id()    const { return order_id; }
    int get_total_price() const { return total_price; }
    OrderStatus get_status() const { return status; }
    string get_customer() const { return customer_name; }

    // --- НОВИЙ МЕТОД: перевірка, чи можна редагувати ---
    bool is_editable() const {
        return status != OrderStatus::completed && status != OrderStatus::cancelled;
    }

    // --- Дозволені переходи ---
    vector<OrderStatus> get_allowed_transitions() const {
        switch (status) {
            case OrderStatus::created:
                return { OrderStatus::approved, OrderStatus::cancelled };
            case OrderStatus::approved:
                return { OrderStatus::completed, OrderStatus::cancelled };
            case OrderStatus::completed:
            case OrderStatus::cancelled:
                return {}; // Кінцеві статуси
        }
        return {};
    }

    // --- Зміна статусу ---
    bool change_status(OrderStatus new_status) {
        // Якщо поточний статус completed або cancelled, змінювати не можна (хоча allowed_transitions і так порожній)
        if (!is_editable()) return false; 
        
        for (OrderStatus s : get_allowed_transitions()) {
            if (s == new_status) {
                status = new_status;
                updated_at = time(nullptr);
                return true;
            }
        }
        return false;
    }

    // --- Сетери (змінено на bool) ---
    bool change_comment(const string& new_comment) { 
        if (!is_editable()) return false;
        comment = new_comment; 
        updated_at = time(nullptr); 
        return true;
    }
    
    bool change_discount(int new_discount) { 
        if (!is_editable()) return false;
        discount = new_discount; 
        updated_at = time(nullptr); 
        return true;
    }
    
    bool change_address(const string& new_address) { 
        if (!is_editable()) return false;
        delivery_address = new_address; 
        updated_at = time(nullptr); 
        return true;
    }
    
    bool change_phone(const string& new_phone) { 
        if (!is_editable()) return false;
        phone = new_phone; 
        updated_at = time(nullptr); 
        return true;
    }
    
    bool change_products(const vector<OrderItem>& new_items) {
        if (!is_editable()) return false;
        this->items = new_items;
        this->total_price = 0;
        for (const auto& item : this->items) {
            this->total_price += item.get_cost();
        }
        this->updated_at = time(nullptr);
        return true;
    }

    static string serialize_items(const vector<OrderItem>& items) {
        string r;
        for (size_t i = 0; i < items.size(); ++i) {
            if (i) r += " | ";
            r += std::to_string(items[i].product_id) + ", " + items[i].name + ", "
               + std::to_string(items[i].price) + ", " + std::to_string(items[i].quantity) + ", "
               + std::to_string(items[i].cost);
        }
        return r;
    }

    // Серіалізація: статус зберігаємо як число
    string to_string() const {
        ostringstream oss;
        oss << order_id << '\t' << customer_name << '\t' << customer_id << '\t'
            << phone << '\t' << delivery_address << '\t'
            << static_cast<int>(status) << '\t' // <--- Збереження як int
            << serialize_items(items) << '\t' << discount << '\t' << comment << '\t'
            << static_cast<long long>(created_at) << '\t'
            << static_cast<long long>(updated_at) << '\t' << total_price;
        return oss.str();
    }
};