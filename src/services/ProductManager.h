#pragma once
#include <vector>
#include <sstream>
#include <fstream>
#include <iostream>
#include <string>
#include <format> // Для форматування таблиці (C++20)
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

            // Змінні для зчитування з файлу
            string s_product_id, name, description;
            string s_price, s_quantity;

            istringstream iss(line);
            
            // ВАЖЛИВО: Порядок читання суворо відповідає порядку запису у save_to_file!
            // 1. ID
            // 2. Назва
            // 3. Опис
            // 4. Ціна
            // 5. Кількість
            getline(iss, s_product_id, '\t');
            getline(iss, name, '\t');
            getline(iss, description, '\t');
            getline(iss, s_price, '\t');
            getline(iss, s_quantity, '\t');

            try {
                // Перетворюємо рядки у числа
                int product_id = stoi(s_product_id);
                int price      = stoi(s_price);
                int quantity   = stoi(s_quantity);

                // Викликаємо конструктор Product
                Product product(
                    product_id,   
                    name,         
                    price,        
                    quantity,     
                    description   
                );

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

    // Метод для виводу всіх товарів у вигляді таблиці
    void show_all_products() {
        if (products.empty()) {
            cout << "Список товарів порожній.\n";
            return;
        }

        // Заголовки таблиці
        cout << format("{:<10} {:<30} {:<12} {:<10}\n", "ID", "Назва", "Ціна (грн)", "К-сть");
        cout << string(66, '-') << "\n";

        for (const auto& p : products) {
            string name = p.name;
            // Обрізаємо назву, якщо вона довша 30 символів, щоб таблиця не їхала
            if (name.size() > 30) {
                name = name.substr(0, 30);
            }

            // Форматуємо ціну (переводимо з копійок у гривні діленням на 100.0)
            cout << format("{:<10} {:<30} {:<12.2f} {:<10}\n",
                p.product_id,
                name,
                p.price / 100.0,
                p.quantity);
        }
    }

    // Метод для збереження продуктів у файл
    void save_to_file() {
        ofstream file("data/products.txt");
        if (!file.is_open()) {
            cout << "Не вдалося відкрити файл для запису!" << endl;
            return;
        }

        for (int i = 0; i < products.size(); i++) {
            // Порядок запису: ID -> Назва -> Опис -> Ціна -> Кількість
            file << products[i].product_id << '\t'
                 << products[i].name << '\t'
                 << products[i].description << '\t'
                 << products[i].price << '\t'
                 << products[i].quantity << '\n';
        }
        file.close();
    }
};