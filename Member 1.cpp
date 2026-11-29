#include "member 1.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
void displayWelcomeScreen(){
    cout<<"========== WELCOME TO CINEVAULT =========="<<endl;
    cout<<"1. Customer Login = "<<endl;
    cout<<"2. Customer Registration = "<<endl;
    cout<<"3. Admin Login = "<<endl;
    cout<<"4. Exit"<<endl;
    cout<<"=========================================="<<endl;
}
void regesterCustomer(){
    string username,password;
    cout<<"---- CUSTOMER REGISTRATION ----"<<endl;
    cout<<"Enter username: ";
    cin>>username;
    cout<<"Enter password: ";
    cin>>password;
    ofstream outFile("customers.txt",ios::app);
    outFile<<username<<" "<<password<<endl;
    outFile.close();

    cout<<"Registration Successful!"<<endl;
}




int main(){
    int choice;
    do{
        displayWelcomeScreen();
        cout<<"Enter your choice: ";
        cin>>choice;
    }
}

