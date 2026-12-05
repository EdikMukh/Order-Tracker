 #include <iostream>
#include <windows.h>
#include <string>
#include <fstream>
#include <vector>
#include <direct.h>
#include "./utils/file_utils.h"
#include "./ui/handlers/add_order.h"
#include "ui/OrderControler.h"

 using namespace std;
 bool append_to_file(string path, string text);

 
 
 void seeOneOrder(OrderController& controller){
    controller.find_order();



 };
 void updateOrder(){cout << "update order;" << "\n";}
 void deleteOrder(){cout << "delete order;" << "\n";}
 void createOrder(){cout << "create order;" << "\n";}
 void exit_app(){cout << "exit;" << "\n";}

void main_menu(OrderController& controller){
    string choice;
    bool is_choice_made = false;
    while(!is_choice_made){
        cout <<"--------------------"<< endl;
        cout <<"========MENU========" << endl;
        cout <<"1. Додати замовлення;"<< endl;
        cout <<"2. Переглянути усі замовлення;"<< endl;
        cout <<"3. Переглянути одне замовлення;"<< endl;
        cout <<"4. Редагувати замовлення;"<< endl;
        cout <<"5. Видалити замовлення;"<< endl;
        cout <<"6. Сформувати звіт;"<< endl;
        cout <<"0. Вихід."<< endl;
        cout <<"--------------------"<< endl;
        cout <<"Зробіть свій вибір: ";
        cin >> choice;
        int correct_choice = -1;
        try
        {
            correct_choice = stoi(choice);
        }
        catch(...)
        {
            cout << "Введіть число"<<endl;
        }
        
        switch (correct_choice) {

            case 1:
                add_order();
                is_choice_made = true;
                break;
            case 2:
                controller.view_all_orders();
                is_choice_made = true;
                break;
            case 3:
                seeOneOrder(controller);
                is_choice_made = true;
                break;
            case 4:
                updateOrder();
                is_choice_made = true;
                break;
            case 5:
                deleteOrder();
                is_choice_made = true;
                break;
            case 6:
                createOrder();
                is_choice_made = true;
                break;
            case 0:
                is_choice_made = false;   
                cout << "exit;\n";
                break;
            default:
                cout << "Неправильний вибір. Спробуйте ще раз.\n";
                cout << "Натисніть Enter, щоб продовжити.\n";
                is_choice_made = true;
                break;            
        }

    }}  


  int main(){
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        _mkdir("data");
        OrderController controller;
        main_menu(controller);
    // vector<string> lines = read_file("data/orders.txt");
    // for (const string &item : lines)
    //         cout << item << endl;
    

    return 0;
  }