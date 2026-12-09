#pragma once
#include <vector>
#include <sstream>
#include <fstream>
#include <iostream>
#include <string>
#include <iomanip>
#include "../domain/Product.h"
#include "../utils/file_utils.h"

using namespace std;

class ProductManager {
public:
    vector<Product> products;

    ProductManager() {
        read_from_file();
        cout << "Product " << products.size() << endl;
    }

    void read_from_file() {
        vector<string> lines = read_file("data/products.txt");

        for (int i = 0; i < lines.size(); i++) {
            string line = lines[i];
            if (line.empty()) continue;

            string s_product_id, name, description;
            string s_price, s_quantity;

            istringstream iss(line);
            // ВАЖЛИВО: Порядок читання тепер збігається з порядком запису!
            getline(iss, s_product_id, '\t');
            getline(iss, name, '\t');
            getline(iss, description, '\t');
            getline(iss, s_price, '\t');
            getline(iss, s_quantity, '\t');

            try {
                int product_id = stoi(s_product_id);
                int price      = stoi(s_price);
                int quantity   = stoi(s_quantity);

                Product product(product_id, name, price, quantity, description);
                products.push_back(product);
            } 
            catch (const exception& e) {
                cout << "Невалідні дані у рядку " << (i + 1) 
                     << ": неможливо додати продукт. Пропущено." << endl;
            }
        }
    }

    Product* find_by_id(int id) {
        for (int i = 0; i < products.size(); i++) {
            if (products[i].product_id == id) {
                return &products[i];
            }
        }
        return nullptr;
    }

    // --- ДОДАНО: Метод для виводу всіх товарів ---
    void show_all_products() {
        if (products.empty()) {
            cout << "Список товарів порожній.\n";
            return;
        }

        cout << left 
             << setw(10) << "ID" 
             << setw(30) << "Назва" 
             << setw(12) << "Ціна" 
             << setw(10) << "К-сть" << "\n";
        cout << string(62, '-') << "\n";

        for (const auto& p : products) {
            string name = p.name;
            if (name.size() > 30) name = name.substr(0, 30);

            ostringstream price_ss;
            price_ss << fixed << setprecision(2) << (p.price / 100.0);

            cout << left 
                 << setw(10) << p.product_id
                 << setw(30) << name
                 << setw(12) << price_ss.str()
                 << setw(10) << p.quantity << "\n";
        }
    }

    void save_to_file() {
        ofstream file("data/products.txt");
        if (!file.is_open()) {
            cout << "Не вдалося відкрити файл для запису!" << endl;
            return;
        }

        for (int i = 0; i < products.size(); i++) {
            file << products[i].product_id << '\t'
                 << products[i].name << '\t'
                 << products[i].description << '\t'
                 << products[i].price << '\t'
                 << products[i].quantity << '\n';
        }
        file.close();
    }
};