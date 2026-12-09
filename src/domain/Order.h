#pragma once
#include <string>
#include <vector>
#include <ctime>
#include <sstream>
#include "OrderItem.h"
#include "OrderStatus.h"

using namespace std;

class Order {
public:
    int order_id;
    string customer_name;
    int customer_id;
    string phone;
    string delivery_address;
    OrderStatus status;
    vector<OrderItem> items;
    int discount;
    string comment;
    time_t created_at;
    time_t updated_at;
    int total_price;

    // Конструктор 1: для створення нового замовлення
    Order(int order_id, string customer_name, int customer_id, string phone,
          string delivery_address, vector<OrderItem> items,
          int discount, string comment)
    {
        this->order_id         = order_id;
        this->customer_name    = customer_name;
        this->customer_id      = customer_id;
        this->phone            = phone;
        this->delivery_address = delivery_address;
        this->status           = OrderStatus::created;
        this->items            = items;
        this->discount         = discount;
        this->comment          = comment;
        this->created_at       = time(nullptr);
        this->updated_at       = time(nullptr);
        this->total_price      = 0;
        for (auto& item : items) {
            total_price += item.get_cost();
        }
    };

    // Конструктор 2: для читання з файлу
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
    string get_status()   const { return status_to_string(status); }
    string get_customer() const { return customer_name; }
    
    // --- Сетери, яких не вистачало ---
    void change_comment(const string& new_comment) {
        comment = new_comment;
        updated_at = time(nullptr);
    }

    void change_discount(int new_discount) {
        discount = new_discount;
        updated_at = time(nullptr);
    }

    void change_address(const string& new_address) {
        delivery_address = new_address;
        updated_at = time(nullptr);
    }

    // --- Методи для роботи зі статусами ---
    vector<OrderStatus> get_allowed_transitions() const {
        vector<OrderStatus> allowed;
        if (status == OrderStatus::created) {
            allowed.push_back(OrderStatus::approved);
            allowed.push_back(OrderStatus::cancelled);
        }
        else if (status == OrderStatus::approved) {
            allowed.push_back(OrderStatus::completed);
            allowed.push_back(OrderStatus::cancelled);
        }
        return allowed;
    }

    bool change_status(OrderStatus new_status) {
        vector<OrderStatus> allowed = get_allowed_transitions();
        for (OrderStatus s : allowed) {
            if (s == new_status) {
                status = new_status;
                updated_at = time(nullptr);
                return true;
            }
        }
        return false;
    }

    static string serialize_items(const vector<OrderItem>& items) {
        string r;
        for (size_t i = 0; i < items.size(); ++i) {
            if (i) r += " | ";
            r += std::to_string(items[i].product_id) + ", "
               + items[i].name + ", "
               + std::to_string(items[i].price) + ", "
               + std::to_string(items[i].quantity) + ", "
               + std::to_string(items[i].cost);
        }
        return r;
    }

    string to_string() const {
        ostringstream oss;

        oss << order_id                    << '\t'
            << customer_name               << '\t'
            << customer_id                 << '\t'
            << phone                       << '\t'
            << delivery_address            << '\t'
            << status_to_string(status)    << '\t'
            << serialize_items(items)      << '\t'
            << discount                    << '\t'
            << comment                     << '\t'
            << static_cast<long long>(created_at) << '\t'
            << static_cast<long long>(updated_at) << '\t'
            << total_price;

        return oss.str();
    }
};