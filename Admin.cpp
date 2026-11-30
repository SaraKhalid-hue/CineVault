#include <iostream>
#include "Admin.h"
#include <fstream>

using namespace std;

// Function Definitions

void registration()
{
    string name, username, password;

    cout << "===== CUSTOMER REGISTRATION =====" << endl;

    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    cout << "Registration Details Entered Successfully!" << endl;

    cout << "Name: " << name << endl;
    cout << "Username: " << username << endl;
}

void customerLogin()
{
    cout << "Customer Login Selected!" << endl;
}

void adminLogin()
{
    cout << "Admin Login Selected!" << endl;
}
// main function

int main()
{
    int choice;

    do
    {
        cout << "\n========================" << endl;
        cout << "       CINEVAULT     " << endl;
        cout << "========================" << endl;

        cout << "1. Customer Registration" << endl;
        cout << "2. Customer Login" << endl;
        cout << "3. Admin Login" << endl;
        cout << "4. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                registration();
                break;

            case 2:
                customerLogin();
                break;

            case 3:
                adminLogin();
                break;

            case 4:
                cout << "Thank you for using Sign World!" << endl;
                break;

            default:
                cout << "Invalid Choice!" << endl;
        }

    } while(choice != 4);

    return 0;
}