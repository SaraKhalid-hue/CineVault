#include <iostream>
#include "member1.h"
#include <fstream>

using namespace std;

void registration()
{
    cout << "Customer Registration Selected!" << endl;
}

void customerLogin()
{
    cout << "Customer Login Selected!" << endl;
}

void adminLogin()
{
    cout << "Admin Login Selected!" << endl;
}

int main()
{
    int choice;

    do
    {
        cout << "\n========================" << endl;
        cout << "       CINEVAULT      " << endl;
        cout << "========================" << endl;

        cout << "1. Customer Registration" << endl;
        cout << "2. Customer Login" << endl;
        cout << "3. Admin Login" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter your choice: ";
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
                cout << "Thank you for using Cineault!" << endl;
                break;

            default:
                cout << "Invalid Choice!" << endl;
        }

    } while(choice != 4);

    return 0;
}