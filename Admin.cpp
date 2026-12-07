#include <iostream>
#include "Admin.h"
#include <fstream>

using namespace std;

// Function Definitions

void registration()
{
    string name, username, password;

    cout << "\n===== CUSTOMER REGISTRATION =====" << endl;

    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    // Saving customer details in file

    ofstream customerFile("customers.txt", ios::app);

    if(customerFile.is_open())
    {
        customerFile << name << endl;
        customerFile << username << endl;
        customerFile << password << endl;

        customerFile.close();

        cout << "\nRegistration Successful!" << endl;
        cout << "Your details have been saved." << endl;
    }
    else
    {
        cout << "\nError opening file!" << endl;
    }
}


void customerLogin()
{
    string username, password;
    string savedName, savedUsername, savedPassword;

    bool found = false;

    cout << "\n===== CUSTOMER LOGIN =====" << endl;

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    // Reading customer details from file

    ifstream customerFile("customers.txt");

    if(customerFile.is_open())
    {
        while(getline(customerFile, savedName) &&
              getline(customerFile, savedUsername) &&
              getline(customerFile, savedPassword))
        {
            if(username == savedUsername &&
               password == savedPassword)
            {
                found = true;
                break;
            }
        }

        customerFile.close();

        if(found)
        {
            cout << "\nLogin Successful!" << endl;
            cout << "Welcome to Sign World!" << endl;
        }
        else
        {
            cout << "\nInvalid Username or Password!" << endl;
        }
    }
    else
    {
        cout << "\nNo customer records found!" << endl;
    }
}


void adminLogin()
{
    string adminUsername, adminPassword;

    cout << "\n===== ADMIN LOGIN =====" << endl;

    cout << "Enter admin username: ";
    cin >> adminUsername;

    cout << "Enter admin password: ";
    cin >> adminPassword;

    // Checking admin details

    if(adminUsername == "admin123" &&
       adminPassword == "admin786")
    {
        cout << "\nAdmin Login Successful!" << endl;
        cout << "Welcome Admin!" << endl;
    }
    else
    {
        cout << "\nInvalid Admin Details!" << endl;
    }
}


// Main Function

int main()
{
    int choice;

    do
    {
        cout << "\n========================" << endl;
        cout << "       CINEVAULT       " << endl;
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