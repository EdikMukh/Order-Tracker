#pragma once
#include <string>

using namespace std;


class Product
{
public:
    int product_id;
    string name;
    string description;
    int price;      // Ціну зберігаємо в копійках
    int quantity;   // кількість скільки залишилося на складі

public:
    // ===== КОНСТРУКТОР 1: звичайний (створення вручну) =====
    Product(int product_id, string name, int price, int quantity, string description = "")
    {
        this->product_id  = product_id;
        this->name        = name;
        this->description = description;
        this->price       = price;
        this->quantity    = quantity;
    };
    string get_name(){
        return name;
    };

    int get_price(){
        return price;
    };
};