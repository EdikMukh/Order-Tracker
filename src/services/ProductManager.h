#pragma once
#include <vector>
#include <sstream>
#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include "../domain/Product.h"
#include "../utils/file_utils.h"

using namespace std;

class ProductManager
{
public:
    vector<Product> products;

    ProductManager()
    {
        read_from_file();
        cout << "Товарів завантажено: \t" << products.size() << endl;
    }

    void read_from_file()
    {
        vector<string> lines = read_file("data/products.txt");

        for (int i = 0; i < lines.size(); i++)
        {
            string line = lines[i];
            if (line.empty())
                continue;

            // Видаляємо символ повернення каретки (\r), якщо він є
            line.erase(remove(line.begin(), line.end(), '\r'), line.end());

            // Визначаємо розділювач
            char delim = '\t';
            if (line.find('\t') == string::npos)
            {
                if (line.find(';') != string::npos)
                    delim = ';';
                else if (line.find(',') != string::npos)
                    delim = ',';
            }

            string s_product_id, name, description, s_price, s_quantity;
            istringstream iss(line);

            // Читаємо поля
            getline(iss, s_product_id, delim);
            getline(iss, name, delim);
            getline(iss, s_price, delim);
            getline(iss, s_quantity, delim);
            getline(iss, description, delim);

            // Допоміжна функція для видалення пробілів з обох боків
            auto trim = [](string &s)
            {
                s.erase(0, s.find_first_not_of(" \t\r\n"));
                s.erase(s.find_last_not_of(" \t\r\n") + 1);
            };
            trim(s_product_id);
            trim(name);
            trim(description);
            trim(s_price);
            trim(s_quantity);

            try
            {
                int product_id = stoi(s_product_id);
                int price = stoi(s_price);
                int quantity = stoi(s_quantity);

                Product product(product_id, name, price, quantity, description);
                products.push_back(product);
            }
            catch (const exception &e)
            {
                cout << "Невалідні дані у рядку " << (i + 1)
                     << ": неможливо додати продукт. Пропущено." << endl;
            }
        }
    }

    // Бізнес-логіка: повертає посилання на вектор продуктів
    vector<Product> &get_all_products()
    {
        return products;
    }

    Product *find_by_id(int id)
    {
        for (int i = 0; i < products.size(); i++)
        {
            if (products[i].product_id == id)
            {
                return &products[i];
            }
        }
        return nullptr;
    }

    void save_to_file()
    {
        ofstream file("data/products.txt");
        if (!file.is_open())
        {
            cout << "Не вдалося відкрити файл для запису!" << endl;
            return;
        }

        for (int i = 0; i < products.size(); i++)
        {
            file << products[i].product_id << '\t'
                 << products[i].name << '\t'
                 << products[i].description << '\t'
                 << products[i].price << '\t'
                 << products[i].quantity << '\n';
        }
        file.close();
    }
};