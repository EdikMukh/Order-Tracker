#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <format>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include "../utils/data_utills.h"
#include "../services/OrderManager.h"
#include "../services/ProductManager.h"
#include "../services/UserManager.h"
#include "../domain/Customer.h"
#include "../domain/enums/ShowMode.h"
#include "../domain/enums/SortField.h"
#include "../domain/enums/SortDirection.h"

using namespace std;

class OrderController
{
    static int string_to_int(string &str)
    {
        int result = -1;
        try
        {
            result = stoi(str);
        }
        catch (...)
        {
            cout << "Помилка введення даних" << endl;
        }
        return result;
    }

private:
    OrderManager order_mgr;
    UserManager user_mgr;
    ProductManager prod_mgr;

public:
    // 1. Створити замовлення
        // 1. Створити замовлення
    void create_order()
    {
        string str;
        int u_id;

        // --- 1. Введення ID клієнта ---
        cout << "ID клієнта: ";
        cin >> str;
        do
        {
            u_id = string_to_int(str);
            if (u_id < 0)
            {
                cout << "Некоректний ID, спробуйте ще раз: ";
                cin >> str;
            }
        } while (u_id < 0);

        // --- 1.1. Один виклик find_by_id і локальна змінна ---
        Customer *customer = user_mgr.find_by_id(u_id);
        if (!customer)
        {
            cout << "Клієнта не знайдено!\n";
            return;
        }

        // --- 2. Вибір телефону клієнта ---
        string phone;
        if (customer->phones.empty())
        {
            cout << "У клієнта немає збережених телефонів.\n";
            phone = "";
        }
        else if (customer->phones.size() == 1)
        {
            phone = customer->phones[0];
            cout << "Автоматично обрано єдиний телефон клієнта: " << phone << "\n";
        }
        else
        {
            cout << "У клієнта кілька телефонів:\n";
            for (size_t i = 0; i < customer->phones.size(); ++i)
            {
                cout << "  " << (i + 1) << ") " << customer->phones[i] << "\n";
            }

            int choice = -1;
            do
            {
                cout << "Оберіть телефон (1-" << customer->phones.size() << "): ";
                cin >> str;
                choice = string_to_int(str);
                if (choice < 1 || choice > static_cast<int>(customer->phones.size()))
                {
                    cout << "Невірний вибір. Спробуйте ще раз.\n";
                }
            } while (choice < 1 || choice > static_cast<int>(customer->phones.size()));

            phone = customer->phones[choice - 1];
            cout << "Обрано телефон: " << phone << "\n";
        }

        // ПОКАЗ СПИСКУ ВСІХ ТОВАРІВ ПЕРЕД ВИБОРОМ
        cout << "\n--- ДОСТУПНІ ТОВАРИ ---\n";
        show_all_products();
        cout << "-----------------------\n\n";

        // --- 3. Додавання товарів до замовлення ---
        vector<OrderItem> items;
        long long total_price = 0; // у копійках
        bool is_add_item = true;

        do
        {
            cout << "ID товару (0 - завершити): ";
            cin >> str;

            int p_id;
            do
            {
                p_id = string_to_int(str);
                if (p_id < 0)
                {
                    cout << "Некоректний ID, спробуйте ще раз: ";
                    cin >> str;
                }
            } while (p_id < 0);

            if (p_id == 0)
            {
                break;
            }

            Product *p = prod_mgr.find_by_id(p_id);
            if (!p)
            {
                cout << "Товару з таким ID немає!\n";
                continue;
            }

            // --- 4. Перевірка наявності на складі ---
            int quantity = 0;
            do
            {
                cout << "Введіть кількість (доступно: " << p->quantity << "): ";
                cin >> str;
                quantity = string_to_int(str);
                if (quantity <= 0)
                {
                    cout << "Кількість має бути більшою за 0.\n";
                }
                else if (quantity > p->quantity)
                {
                    cout << "Недостатньо товару на складі! Доступно: "
                         << p->quantity << "\n";
                    quantity = 0;
                }
            } while (quantity <= 0);

            try
            {
                OrderItem order_item(p, quantity);
                items.push_back(order_item);
                total_price += static_cast<long long>(order_item.get_cost());

                // --- 5. Оновлення залишків на складі ---
                p->quantity -= quantity;

                cout << "Додано: " << p->name
                     << " x" << quantity
                     << " (залишок: " << p->quantity << ")\n";
            }
            catch (...)
            {
                cout << "Не вдалось створити пункт замовлення" << endl;
                continue;
            }

            cout << "Чи додати ще товар (y/n)? ";
            string add_more;
            cin >> add_more;
            if (add_more != "y")
            {
                is_add_item = false;
            }
        } while (is_add_item);

        // --- 6. Не дозволяти створювати замовлення без товарів ---
        if (items.empty())
        {
            cout << "Замовлення не створено: не додано жодного товару.\n";
            return;
        }

        // --- 7. Збереження замовлення (id генерується всередині add_order) ---
        order_mgr.add_order(
            customer->user_name,
            u_id,
            phone,
            customer->address,
            items,
            0,
            "");

        // --- 8. Зберегти оновлені залишки товарів ---
        prod_mgr.save_to_file();

        cout << "Успішно створено замовлення на суму "
             << format("{:.2f}", total_price / 100.0) << " грн\n";
    }

    // 2. Короткий список усіх замовлень
    void show_orders(ShowMode &mode, SortField &field, SortDirection &direction)
    {
        vector<Order> &list = order_mgr.get_all_orders();

        if (list.empty())
        {
            cout << "Список замовлень порожній.\n";
            return;
        };

        vector<Order> show_list = list;
        switch (mode)
        {
        case ShowMode::sort:
        {
            auto sort_callback = [&field, &direction](const Order &a, const Order &b)
            {
                switch (field)
                {
                case SortField::name:
                    return direction == SortDirection::ascending ? a.get_customer() < b.get_customer() : a.get_customer() > b.get_customer();
                case SortField::created_at:
                    return direction == SortDirection::ascending ? a.created_at < b.created_at : a.created_at > b.created_at;
                case SortField::total:
                    return direction == SortDirection::ascending ? a.get_total_price() < b.get_total_price() : a.get_total_price() > b.get_total_price();
                default:
                    return false;
                }
            };
            sort(show_list.begin(), show_list.end(), sort_callback);
            break;
        }
        case ShowMode::filter:
            show_list = list;
            break;
        default:
            break;
        }

        cout << format("{:<10} {:<40} {:<12} {:<25} {:<20}\n",
                       "order_id", "user_name", "total", "order_status", "updated_at");

        cout << string(117, '-') << "\n";

        for (const auto &o : show_list)
        {
            string updated_at = data_to_string(o.updated_at);

            string name = o.customer_name;
            if (name.size() > 60)
            {
                name = name.substr(0, 60) + "...";
            }

            cout << format("{:<10} {:<40} {:<12.2f} {:<25} {:<20}\n",
                           o.order_id,
                           name,
                           o.total_price / 100.0,
                           status_to_string(o.status), // <--- ВИКЛИК ФУНКЦІЇ ДЛЯ ТЕКСТУ
                           updated_at);
        }
        cout << string(117, '-') << "\n";
    }

    // 5. Пошук замовлення за id
    void find_order()
    {
        int id;
        cout << "Введіть id замовлення: ";
        cin >> id;

        Order *o = order_mgr.find_by_id(id);
        if (o == nullptr)
        {
            cout << "Замовлення з id " << id << " не знайдено.\n";
            return;
        }

        string created = data_to_string(o->created_at);
        string updated = data_to_string(o->updated_at);

        cout << "\n=== Знайдене замовлення ===\n";
        cout << format("{:<20} {}\n", "order_id", o->order_id);
        cout << format("{:<20} {}\n", "customer_name", o->customer_name);
        cout << format("{:<20} {}\n", "customer_id", o->customer_id);
        cout << format("{:<20} {}\n", "phone", o->phone);
        cout << format("{:<20} {}\n", "delivery_address", o->delivery_address);
        cout << format("{:<20} {}\n", "status", status_to_string(o->status));
        cout << format("{:<20} {}\n", "discount", o->discount);
        cout << format("{:<20} {}\n", "comment", o->comment);
        cout << format("{:<20} {}\n", "created_at", created);
        cout << format("{:<20} {}\n", "updated_at", updated);
        cout << format("{:<20} {:.2f}\n", "total_price", o->total_price / 100.0);

        cout << "\n--- Товари у замовленні ---\n";
        if (o->items.empty())
        {
            cout << "  (немає товарів)\n";
        }
        else
        {
            cout << format("{:<12} {:<25} {:<10} {:<10} {:<12}\n",
                           "product_id", "name", "price", "quantity", "cost");
            cout << string(69, '-') << "\n";

            for (auto &item : o->items)
            {
                cout << format("{:<12} {:<25.25} {:<10.2f} {:<10} {:<12.2f}\n",
                               item.product_id,
                               item.name,
                               item.price / 100.0,
                               item.quantity,
                               item.cost / 100.0);
            }
        }
        cout << "\n";
    }

    // 4. Змінити статус
    void edit_status()
    {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        // Отримуємо об'єкт через наявний механізм пошуку (без копії)
        Order *o = order_mgr.find_by_id(id);
        if (!o)
        {
            cout << "Замовлення не знайдено.\n";
            return;
        }

        // Виводимо поточний статус (перетворюємо в int для виводу)
        cout << "Поточний статус: " << static_cast<int>(o->status) << "\n";

        // Отримуємо дозволені переходи
        vector<OrderStatus> allowed = o->get_allowed_transitions();

        // Якщо порожній вектор — змінити неможливо
        if (allowed.empty())
        {
            cout << "Статус змінити неможливо (кінцевий статус).\n";
            return;
        }

        // Показуємо дозволені варіанти
        cout << "Дозволені переходи:\n";
        for (size_t i = 0; i < allowed.size(); ++i)
        {
            cout << "  " << (i + 1) << ") " << static_cast<int>(allowed[i]) << "\n";
        }

        // Отримуємо вибір користувача
        int choice;
        cout << "Оберіть варіант: ";
        cin >> choice;

        if (choice < 1 || choice > static_cast<int>(allowed.size()))
        {
            cout << "Невірний вибір.\n";
            return;
        }

        OrderStatus new_status = allowed[choice - 1];

        // Викликаємо change_status для знайденого об'єкта
        if (o->change_status(new_status))
        {
            order_mgr.save_to_file();
            cout << "Статус успішно змінено.\n";
        }
        else
        {
            cout << "Не вдалося змінити статус.\n";
        }
    }

    // 4.1. Редагувати коментар
    void edit_comment()
    {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        Order *o = order_mgr.find_by_id(id);
        if (!o)
        {
            cout << "Замовлення з id " << id << " не знайдено.\n";
            return;
        }

        cout << "Поточний коментар: \""
             << (o->comment.empty() ? "(порожній)" : o->comment) << "\"\n";

        cout << "Новий коментар: ";
        cin.ignore();
        string new_comment;
        getline(cin, new_comment);

        o->change_comment(new_comment);
        order_mgr.save_to_file();
        cout << "Коментар оновлено.\n";
    }

    // 4.2. Редагувати знижку
    void edit_discount()
    {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        Order *o = order_mgr.find_by_id(id);
        if (!o)
        {
            cout << "Замовлення з id " << id << " не знайдено.\n";
            return;
        }

        cout << "Поточна знижка: " << o->discount << " %\n";

        string str;
        int new_discount = -1;
        do
        {
            cout << "Нова знижка (0-100): ";
            cin >> str;
            new_discount = string_to_int(str);
            if (new_discount < 0 || new_discount > 100)
            {
                cout << "Знижка має бути в межах 0-100.\n";
                new_discount = -1;
            }
        } while (new_discount < 0);

        o->change_discount(new_discount);
        order_mgr.save_to_file();
        cout << "Знижку оновлено.\n";
    }

    // 4.3. Редагувати адресу доставки
    void edit_address()
    {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        Order *o = order_mgr.find_by_id(id);
        if (!o)
        {
            cout << "Замовлення з id " << id << " не знайдено.\n";
            return;
        }

        cout << "Поточна адреса: \""
             << (o->delivery_address.empty() ? "(порожня)" : o->delivery_address) << "\"\n";

        cout << "Нова адреса: ";
        cin.ignore();
        string new_address;
        getline(cin, new_address);

        o->change_address(new_address);
        order_mgr.save_to_file();
        cout << "Адресу оновлено.\n";
    }

    // 4.4. Редагувати контактний телефон
    void edit_phone()
    {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        Order *o = order_mgr.find_by_id(id);
        if (!o)
        {
            cout << "Замовлення з id " << id << " не знайдено.\n";
            return;
        }

        Customer *customer = user_mgr.find_by_id(o->customer_id);
        if (!customer)
        {
            cout << "Клієнта з id " << o->customer_id << " не знайдено.\n";
            return;
        }

        if (customer->phones.empty())
        {
            cout << "У клієнта немає збережених телефонів.\n";
            return;
        }

        cout << "Поточний телефон у замовленні: \"" << o->phone << "\"\n";
        cout << "Доступні телефони клієнта:\n";
        for (size_t i = 0; i < customer->phones.size(); ++i)
        {
            cout << "  " << (i + 1) << ") " << customer->phones[i] << "\n";
        }

        string str;
        int choice = -1;
        do
        {
            cout << "Оберіть телефон (1-" << customer->phones.size() << "): ";
            cin >> str;
            choice = string_to_int(str);
            if (choice < 1 || choice > static_cast<int>(customer->phones.size()))
            {
                cout << "Невірний вибір. Спробуйте ще раз.\n";
            }
        } while (choice < 1 || choice > static_cast<int>(customer->phones.size()));

        string new_phone = customer->phones[choice - 1];

        o->change_phone(new_phone);
        order_mgr.save_to_file();
        cout << "Телефон у замовленні оновлено: " << new_phone << "\n";
    }

    // 4.5. Редагувати список товарів
    void edit_products()
    {
        int id;
        cout << "ID замовлення: ";
        cin >> id;

        Order *o = order_mgr.find_by_id(id);
        if (!o)
        {
            cout << "Замовлення з id " << id << " не знайдено.\n";
            return;
        }

        if (o->status == OrderStatus::completed || o->status == OrderStatus::cancelled)
        {
            cout << "Неможливо редагувати товари в завершеному або скасованому замовленні.\n";
            return;
        }

        cout << "Поточні товари у замовленні:\n";
        for (const auto &item : o->items)
        {
            cout << " - " << item.name << " x" << item.quantity << "\n";
        }

        // Повертаємо старі товари на склад
        for (const auto &item : o->items)
        {
            Product *p = prod_mgr.find_by_id(item.product_id);
            if (p)
                p->quantity += item.quantity;
        }

        cout << "\n--- ДОСТУПНІ ТОВАРИ ---\n";
        show_all_products();
        cout << "-----------------------\n\n";

        vector<OrderItem> new_items;
        bool is_add_item = true;
        string str;

        do
        {
            cout << "ID товару (0 - завершити): ";
            cin >> str;

            int p_id;
            do
            {
                p_id = string_to_int(str);
                if (p_id < 0)
                {
                    cout << "Некоректний ID, спробуйте ще раз: ";
                    cin >> str;
                }
            } while (p_id < 0);

            if (p_id == 0)
            {
                break;
            }

            Product *p = prod_mgr.find_by_id(p_id);
            if (!p)
            {
                cout << "Товару з таким ID немає!\n";
                continue;
            }

            int quantity = 0;
            do
            {
                cout << "Введіть кількість (доступно: " << p->quantity << "): ";
                cin >> str;
                quantity = string_to_int(str);
                if (quantity <= 0)
                {
                    cout << "Кількість має бути більшою за 0.\n";
                }
                else if (quantity > p->quantity)
                {
                    cout << "Недостатньо товару на складі! Доступно: " << p->quantity << "\n";
                    quantity = 0;
                }
            } while (quantity <= 0);

            try
            {
                OrderItem order_item(p, quantity);
                new_items.push_back(order_item);

                // Резервуємо товар
                p->quantity -= quantity;

                cout << "Додано: " << p->name << " x" << quantity << " (залишок: " << p->quantity << ")\n";
            }
            catch (...)
            {
                cout << "Не вдалось створити пункт замовлення" << endl;
                continue;
            }

            cout << "Чи додати ще товар (y/n)? ";
            string add_more;
            cin >> add_more;
            if (add_more != "y")
            {
                is_add_item = false;
            }
        } while (is_add_item);

        if (new_items.empty())
        {
            cout << "Список товарів порожній. Зміни не збережено (товари повернуто на склад).\n";
            prod_mgr.save_to_file();
            return;
        }

        // Передаємо новий список у Order
        o->change_products(new_items);

        // Зберігаємо зміни
        order_mgr.save_to_file();
        prod_mgr.save_to_file();

        cout << "Список товарів успішно оновлено. Нова сума: "
             << format("{:.2f}", o->total_price / 100.0) << " грн\n";
    }

    // ДОДАНО: Показати всі товари
    void show_all_products()
    {
        vector<Product> &list = prod_mgr.get_all_products();

        if (list.empty())
        {
            cout << "Список товарів порожній.\n";
            return;
        }

        cout << "ID   | Назва                                       | Ціна       | К-сть\n";
        cout << "--------------------------------------------------------------------------------\n";

        for (const auto &p : list)
        {
            string name = p.name;

            // 1. Видаляємо невидимі символи (табуляція, повернення каретки)
            name.erase(remove(name.begin(), name.end(), '\t'), name.end());
            name.erase(remove(name.begin(), name.end(), '\r'), name.end());
            name.erase(remove(name.begin(), name.end(), '\n'), name.end());

            // 2. !!! ТУТ БУЛО ОБРІЗАННЯ !!!
            // Ми прибрали код, який обрізав назву і додавав "..."
            // Тепер назва буде виводитись повністю.
            // 3. Ручне вирівнювання (компенсація кирилиці)
            // Рахуємо реальну кількість символів (а не байтів)
            int visual_length = 0;
            for (size_t i = 0; i < name.length(); ++i)
            {
                if ((name[i] & 0xC0) != 0x80)
                    visual_length++;
            }

            // Додаємо пробіли, поки візуальна довжина не стане 44 символи
            while (visual_length < 44)
            {
                name += " ";
                visual_length++;
            }

            ostringstream price_ss;
            price_ss << fixed << setprecision(2) << (p.price / 100.0);
            string price_str = price_ss.str();
            while (price_str.length() < 10)
                price_str += " ";

            // Виводимо
            cout << left << setw(4) << p.product_id << " | "
                 << name << " | "
                 << price_str << " | "
                 << p.quantity << "\n";
        }
    }
};