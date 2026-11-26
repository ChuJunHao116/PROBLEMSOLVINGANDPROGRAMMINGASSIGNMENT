#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

void clearScreen() {
    system("cls");
}

// Displays the main menu with ASCII art logo
void disp_menu() {
    cout << "\033[1;36m";
    cout << " /$$$$$$$       \n";
    cout << "| $$__  $$      \n";
    cout << "| $$  \\ $$      \n";
    cout << "| $$$$$$$       \n";
    cout << "| $$__  $$      \n";
    cout << "| $$  \\ $$      \n";
    cout << "| $$$$$$$/      \n";
    cout << "|_______/       \033[0m\n\n";

    cout << "\033[1;36mWelcome to brendan Gadget Shop\033[0m\n\n";
    cout << "1.Order entry\n";
    cout << "2.Exit\n";

    return;
}


struct CartItem {
    int id = 1;
    string category = "";
    string name = "";
    double price = 0.0;
    int quantity = 0;
};

struct buycart {
    int id = 1;
    string name = "";
    double price = 0.0;
    int quantity = 0;
    double sum = 0.0;
};

#include "sample.h"

int main(){
    const int MAX_PRODUCTS = 100;
    CartItem products[MAX_PRODUCTS];
    map<int, string> categoryMap;
    map<string, pair<double, int>> cartMap;
    int count = loadProducts("menu.txt", categoryMap, products);
    int decide,choice,n;
    string continueinput;
    double sum = 0.0,total = 0.0 ,payment = 0.0;
    do {
        clearScreen();
        disp_menu();
        choice = getIntInput("Enter your choice: ");
        switch (choice){
            case 1:{
                do {
                    clearScreen();
                    for (const auto& pair : categoryMap) {        
                    cout << pair.first << " | " << pair.second << endl;
                        }
                    decide = getIntInput("\nChoose a category to display:");                    
                    switch (decide){
                        case 1:{
                            clearScreen();
                            cout << categoryMap[1] << endl;
                            disp_item(products, count , categoryMap[1]);                
                            buy(products, cartMap,categoryMap[1],count);
                            break;            
                        }

                        case 2:{
                            clearScreen();
                            cout << categoryMap[2] << endl;
                            disp_item(products, count , categoryMap[2]);
                            buy(products, cartMap,categoryMap[2],count);
                            break;
                        }

                        case 3:{
                            clearScreen();
                            cout << categoryMap[3] << endl;
                            disp_item(products, count , categoryMap[3]);
                            buy(products, cartMap,categoryMap[3],count);
                        break;
                        }
                        
                        default :
                        {
                        cout << "\033[1;31mInvalid category number.\033[0m" << endl;
                        cout << "Press Enter to continue...";
                        cin.get(); 
                        cin.get();
                        continue;                       
                        }
                    }

                    cout << "Do you want continue? Y/N\n";
                    cin >> continueinput;
                }while (continueinput != "N" && continueinput != "n" );
                
                clearScreen();
                for (const auto& item : cartMap) {
                    sum = item.second.first*item.second.second;
                    cout << item.first << " | "
                        << "RM " << fixed << setprecision(2) << item.second.first << " | "
                        << item.second.second <<  " | "
                        << fixed << setprecision(2) << " RM " << sum << endl;;
                        total += sum;
                }
                paymentvoid(total,payment);
                quantitycal(cartMap,products,count);
                updateMenuFile(products,count,"menu.txt");
                generateReceipt(cartMap, total, payment, "receipt.txt");
                }
                

                case 2:
                clearScreen();
                cout << "Exiting menu. Goodbye!\n";
                break;
    
            default:
                clearScreen();
                cout << "\033[1;31mInvalid choice. Please try again.\033[0m\n";
                cout << "Press Enter to continue...";
                cin.get();
                cin.get();
                continue;
            }
    }while (choice!=2);
    return 0;
}

