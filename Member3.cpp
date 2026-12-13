#include <iostream>
#include <iomanip>
#include "member2.h"
#include "Member3.h"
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

       savedRecord.close();

   }   else{

        cout<<"Unable To Open Booking Records! ";
    }

}

int main(){       
    
    loadMovies();
    
   // displayBookingRecords();

    int seatnum;     //Seat number
    int Seats;       // number of seats to book
    int const row = 5;      //No. of Rows 
    int const col = 10;     //No. of Columns
    int totalSeats[row][col]={}  ;     // 0 = Available    // 1 = Booked
    int ticketPrice = 1000;
    int TotalPrice = 0;

    int movieIndex = selectMovie();
    if(movieIndex < 0 || movieIndex >=100){
        cout<<"Invalid Movie Selection!" <<endl;
        return 0;
    }

    int timeIndex = selectShowtime( movieIndex);
    if(timeIndex < 0 || timeIndex >= 5){
        cout<<"Invalid ShowTime Selection!" <<endl;
        return 0;
    }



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
    
    if(!(cin>>Seats)){
        cout<<"Invalid Input!"<<endl;
        return 0;
    }
    cout<<endl;


    int SeatsToBeBooked = Seats;
     int BookedSeats[50];
     int SuccessfullyBooked = 0;

if(SeatsToBeBooked < 1 || SeatsToBeBooked > 50){
        cout<<"Not Available ";
 }

else{
    
    for(int x=0;x<SeatsToBeBooked;x++){
         cout<<"Select the seat no.   ";          
         
         if(!(cin>>seatnum)){
            cout<<"Invalid Seat Input! "<<endl;
            return 0;
         }


       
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

    if(SuccessfullyBooked ==0){
        cout<<"No Seats Were Successfully Booked! "<<endl;
        return 0;
    }


    cout<<"Total Seats Booked : "<< SuccessfullyBooked <<endl;
    cout<<"Total Price : "<<TotalPrice <<endl<<endl;




    cout<<"\n========= BOOKING SUCCESSFUL ===========\n\n";

    cout<<"\n============ DETAILS ============\n\n ";
    
    cout<<" Movie Name : "<<movieNames[movieIndex]<<endl;
    cout<<" Timing : "<<movieShowtimes[movieIndex][timeIndex]<<endl;
    cout<<" Total Seats Booked : "<<SuccessfullyBooked<<endl;
    
  for(int s=0;s<SuccessfullyBooked;s++){
                 cout<<"Seat Numbers : "<<BookedSeats[s]<<endl;
                     }

    cout<<" Total Price : "<<TotalPrice<<endl<<endl;




    //"========= Saving Booking Records =========="
     
    ofstream Record("BookingDetails.txt", ios::app);

    if(Record.is_open()){
      
    
    Record<<"Movie Name : " << movieNames[movieIndex] <<endl;
    Record<<"Movie Timing : "<< movieShowtimes[movieIndex][timeIndex] <<endl;
    Record<<"Number Of Seats Booked : "<< SuccessfullyBooked <<endl;

     for(int s=0;s<SuccessfullyBooked;s++){
                 Record<<"Seat Numbers : "<<BookedSeats[s]<<endl;
                     }

    Record<<"Total Price : " << TotalPrice <<endl;
    Record<<"========================================" <<endl <<endl;

    Record.close();

    }

    else{
        cout<<"Unable To Save Booking Record! "<<endl;
    }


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

