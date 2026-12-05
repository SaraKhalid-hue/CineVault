#include <iostream>
#include "member2.h"
#include "Admin.h"

using namespace std;

int main(){                          
    int seatnum;     //Seat number
    int Seats;       // number of seats to book
    int totalSeats[5]={1,0,0,1,0};  // 0 = Available    // 1 = Booked
    

    cout<<"How many seats you want to book?   ";
    cin>>Seats;
    int SeatsToBeBooked = Seats;
    
    for(int x=0;x<SeatsToBeBooked;x++){
         cout<<"Select the seat no.   ";          
         cin>>seatnum;

    if(seatnum<1 || seatnum>5){ 
        cout<<"Not Available<<endl;";
    }
    else if(totalSeats[seatnum-1]==1){
        cout<<"Already Booked"<<endl;
    }
    else if(totalSeats[seatnum-1]==0){
        cout<<"Seat Booked Successfully"<<endl;
        totalSeats[seatnum-1]=1;
    } 
        
    }    
    

    return 0;
}