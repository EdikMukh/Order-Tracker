#pragma once
#include <vector>
#include <sstream>
#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include "../domain/Order.h"
#include "../domain/OrderItem.h"
#include "../utils/file_utils.h"
using namespace std;

class OrderManager
{
private:
    vector<Order> orders;
    int last_id = 0;

public:
    OrderManager()
    {
        read_from_file();
        last_id = 0;
        for (const auto &o : orders)
        {
            if (o.order_id > last_id)
            {
                last_id = o.order_id;
            }
        }
        cout << "Замовлень завантажено: \t" << orders.size() << endl;
    }

    vector<OrderItem> parse_items(const string &s)
    {
        vector<OrderItem> res;
        if (s.empty())
            return res;
        size_t pos = 0;
        while (pos < s.size())
        {
            size_t sep = s.find(" | ", pos);
            string chunk = (sep == string::npos) ? s.substr(pos) : s.substr(pos, sep - pos);
            pos = (sep == string::npos) ? s.size() : sep + 3;
            vector<string> p;
            size_t q = 0;
            while (q <= chunk.size())
            {
                size_t c = chunk.find(", ", q);
                if (c == string::npos)
                {
                    p.push_back(chunk.substr(q));
                    break;
                }
                p.push_back(chunk.substr(q, c - q));
                q = c + 2;
            }
            if (p.size() < 5)
                continue;

            try
            {
                res.push_back(OrderItem(
                    stoi(p[0]), p[1], stoi(p[2]), stoi(p[3]), stoi(p[4]), true));
            }
            catch (...)
            {
            }
        }
        return res;
    }

    string serialize_items(const vector<OrderItem> &items)
    {
        string r;
        for (int i = 0; i < items.size(); i++)
        {
            if (i)
                r += " | ";
            r += to_string(items[i].product_id) + ", " + items[i].name + ", " + to_string(items[i].price) + ", " + to_string(items[i].quantity) + ", " + to_string(items[i].cost);
        }
        return r;
    }

    void read_from_file()
    {
        orders.clear(); // ✅ щоб повторний виклик не дублював замовлення

        vector<string> lines = read_file("data/orders.txt");

        for (int i = 0; i < lines.size(); i++)
        {
            if (lines[i].empty())
                continue;

            string s_oid, customer, s_cid, phone, addr, status, items_str;
            string s_disc, comment, ca, ua, s_tp;

            istringstream iss(lines[i]);
            getline(iss, s_oid, '\t');
            getline(iss, customer, '\t');
            getline(iss, s_cid, '\t');
            getline(iss, phone, '\t');
            getline(iss, addr, '\t');
            getline(iss, status, '\t');
            getline(iss, items_str, '\t');
            getline(iss, s_disc, '\t');
            getline(iss, comment, '\t');
            getline(iss, ca, '\t');
            getline(iss, ua, '\t');
            getline(iss, s_tp, '\t');

            try
            {
                Order order(
                    stoi(s_oid), customer, stoi(s_cid), phone, addr, static_cast<OrderStatus>(stoi(status)),
                    parse_items(items_str), stoi(s_disc), comment,
                    static_cast<time_t>(stoll(ca)), static_cast<time_t>(stoll(ua)),
                    stoi(s_tp));
                orders.push_back(order);
            }
            catch (const exception &)
            {
                cout << "Невалідні дані у рядку " << (i + 1) << ". Пропущено." << endl;
            }
        }
    }

    Order *find_by_id(int id)
    {
        for (int i = 0; i < orders.size(); i++)
            if (orders[i].order_id == id)
                return &orders[i];
        return nullptr;
    }

    void save_to_file()
    {
        ofstream f("data/orders.txt");
        if (!f.is_open())
        {
            cout << "Не вдалося відкрити файл!" << endl;
            return;
        }

        for (int i = 0; i < orders.size(); i++)
        {
            f << orders[i].order_id << '\t'
              << orders[i].customer_name << '\t'
              << orders[i].customer_id << '\t'
              << orders[i].phone << '\t'
              << orders[i].delivery_address << '\t'
              << static_cast<int>(orders[i].status) << '\t'
              << serialize_items(orders[i].items) << '\t'
              << orders[i].discount << '\t'
              << orders[i].comment << '\t'
              << orders[i].created_at << '\t'
              << orders[i].updated_at << '\t'
              << orders[i].total_price << '\t';
        }
        f.close();
    }

    vector<Order> &get_all_orders()
    {
        return orders;
    }

    void add_order(string customer_name, int customer_id, string phone,
                   string delivery_address, vector<OrderItem> items,
                   int discount, string comment)
    {
        try
        {
            // ✅ Виправлено: генеруємо ID тільки якщо замовлення успішно створиться
            int next_id = last_id + 1;

            Order new_o(next_id, customer_name, customer_id, phone,
                        delivery_address, items,
                        discount, comment);

            // Якщо конструктор не викинув помилку, зберігаємо новий ID
            last_id = next_id;
            orders.push_back(new_o);

            // Рекомендую зберігати у файл одразу після додавання,
            // щоб дані не губилися при раптовому закритті програми
            // save_to_file();
        }
        catch (const exception &e)
        {
            cout << "Помилка створення замовлення: " << e.what() << endl;
        }
    }

    // ✅ Генератор унікального id (залишено для сумісності з ТЗ)
    int generate_id()
    {
        last_id += 1;
        return last_id;
    }
};