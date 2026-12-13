#include <iostream>
#include <iomanip>
#include "member2.h"
#include "Admin.h"
#include <fstream>
#include <string>

using namespace std;

void displayBookingRecords(){

    // =========== Opening Saved Record ===========

   ifstream savedRecord("BookingDetails.txt");
   string details;

   if(savedRecord.is_open()){
   
    while(getline(savedRecord,details)){
        
        cout<<details<<endl;
    }

   }
    else{
        cout<<"Unable To Open Booking Records! ";
    }

    savedRecord.close();
}

int main(){             
    
   // displayBookingRecords();

    int seatnum;     //Seat number
    int Seats;       // number of seats to book
    int const row = 5;      //No. of Rows 
    int const col = 10;     //No. of Columns
    int totalSeats[row][col]={}  ;     // 0 = Available    // 1 = Booked
    int count = 0;         //counting booked seats
    int ticketPrice = 1000;
    int TotalPrice = 0;
    int movieIndex = selectMovie();
    int timeIndex = selectShowtime( movieIndex);


    cout<<"\n====== Cinema Ticket Booking System ======\n\n";

    for(int x=0;x<row;x++){
        for(int y=0;y<col;y++){

            if(totalSeats[x][y]==0){
                cout<<"[A]";                             // A = Available
            }                                            // B = Booked
            else{
                cout<<"[B]";
            }

            cout<<" "<<"["<<setw(2)<<x*col+y+1<<"]"<<"    ";
        
            
        } cout<<endl;
        }  cout<<endl;


    cout<<"How many seats you want to book?   ";
    cin>>Seats;
    cout<<endl;
    int SeatsToBeBooked = Seats;
     int BookedSeats[SeatsToBeBooked];
     int SuccessfullyBooked = 0;

if(SeatsToBeBooked < 1 || SeatsToBeBooked > 50){
        cout<<"Not Available ";
 }

else{
    
    for(int x=0;x<SeatsToBeBooked;x++){
         cout<<"Select the seat no.   ";          
         cin>>seatnum;

       
        if(seatnum<1 || seatnum>50){ 
             cout<<"Not Available"<<endl<<endl;
            } 
    
        else{
                 int rowIndex = (seatnum-1) / col ; 
                 int columnIndex = (seatnum-1) % col ;

            if(totalSeats[rowIndex][columnIndex]==1){
                cout<<"Already Booked"<<endl<<endl;
                 }  
    
            else if(totalSeats[rowIndex][columnIndex]==0){
                cout<<"Successfully Booked "<<endl;
                TotalPrice = TotalPrice + ticketPrice;
                  cout<<"Total Price : "<< TotalPrice<<endl<<endl;
                  
                  totalSeats[rowIndex][columnIndex]= 1;

                  BookedSeats[SuccessfullyBooked] = seatnum;
                  SuccessfullyBooked ++ ;

           
                 } 
            }
    
    }   
    for(int x=0;x<row;x++){
        for(int y=0;y<col;y++){
            if( totalSeats[x][y]==1){
                count = count + 1;
            }
        }
    }  
    cout<<"Total Seats Booked : "<<count<<endl;
    cout<<"Total Price : "<<TotalPrice <<endl<<endl;




    cout<<"\n========= BOOKING SUCCESSFUL ===========\n\n";

    cout<<"\n============ DETAILS ============\n\n ";
    
    cout<<" Movie Name : "<<movieNames[movieIndex]<<endl;
    cout<<" Timing : "<<movieShowtimes[movieIndex][timeIndex]<<endl;
    cout<<" Total Seats Booked : "<<count<<endl;
    
  for(int s=0;s<SuccessfullyBooked;s++){
                 cout<<"Seat Numbers : "<<BookedSeats[s]<<",  "<<endl;
                     }

    cout<<" Total Price : "<<TotalPrice<<endl<<endl;




    //"========= Saving Booking Records =========="
     
    ofstream Record("BookingDetails.txt", ios::app);
    Record<<"Movie Name : " << movieNames[movieIndex] <<endl;
    Record<<"Movie Timing : "<< movieShowtimes[movieIndex][timeIndex] <<endl;
    Record<<"Number Of Seats Booked : "<< count <<endl;

     for(int s=0;s<SuccessfullyBooked;s++){
                 Record<<"Seat Numbers : "<<BookedSeats[s]<<",  ";
                     }

    Record<<"Total Price : " << TotalPrice <<endl;

    Record.close();


   // ============= Records Saved ================



    for(int x=0;x<row;x++){
        for(int y=0;y<col;y++){ 

            if(totalSeats[x][y]==0){
                cout<<left<<setw(14)<<"[Available]   ";

            }else{
                cout<<left<<setw(14)<<"[Booked]   ";
            }
        } cout<<endl;
        }  cout<<endl;
    }return 0;
}

