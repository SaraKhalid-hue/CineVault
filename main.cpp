#include <iostream>
#include <fstream>
#include <iomanip>
#include  <string>

using namespace std;

void saveMovies();

// Function Definitions

void registration()
{
    string name, username, password;

   std:: cout << "\n===== CUSTOMER REGISTRATION =====" << endl;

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


bool customerLogin()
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
            return true;
        }
        else
        {
            cout << "\nInvalid Username or Password!" << endl;
            return false;
        }
    }
    else
    {
        cout << "\nNo customer records found!" << endl;
        return false;
    }
}


bool adminLogin()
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
        return true;
    }
    else
    {
        cout << "\nInvalid Admin Details!" << endl;
        return false;
    }
}


const int MAX_MOVIES = 100;
const int MAX_SHOWTIMES = 5;

string movieNames[MAX_MOVIES];
string movieGenres[MAX_MOVIES];
int movieDurations[MAX_MOVIES];

string movieShowtimes[MAX_MOVIES][MAX_SHOWTIMES];
int showtimeCount[MAX_MOVIES];

int movieCount = 0;

// Read a number from the user
int readNumber(string message)
{
    int number;
   cout<<message;
   if(cin>>number)
   {
    cin.ignore(1000,'\n');
    return number;
   }
   cin.clear();
   cin.ignore(1000,'\n');
   return -1;
}

// Load five default movies
void setDefaultMovies()
{
    movieCount = 5;

    movieNames[0] = "Lord Of The Rings";
    movieNames[1] = "Harry Potter";
    movieNames[2] = "Avengers";
    movieNames[3] = "How To Train Your Dragon";
    movieNames[4] = "World War Z";

    movieGenres[0] = "Fantasy";
    movieGenres[1] = "Fantasy";
    movieGenres[2] = "Action";
    movieGenres[3] = "Animation";
    movieGenres[4] = "Horror";

    movieDurations[0] = 178;
    movieDurations[1] = 152;
    movieDurations[2] = 143;
    movieDurations[3] = 98;
    movieDurations[4] = 116;

    for (int i = 0; i < movieCount; i++)
    {
        movieShowtimes[i][0] = "10:00 AM";
        movieShowtimes[i][1] = "02:00 PM";
        movieShowtimes[i][2] = "06:00 PM";

        showtimeCount[i] = 3;
    }

    saveMovies();
}

// Feature 2: Display movie names
void displayMovieNames(string* movies, int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ". " << movies[i] << endl;
    }
}

// Feature 1: Display available movies
// This function displays ONLY movie names
void displayAvailableMovies()
{
    cout << "\n===== AVAILABLE MOVIES =====\n";

    displayMovieNames(movieNames, movieCount);
}

// Feature 3: Display movie details
void displayMovieDetails()
{
    displayAvailableMovies();

    int choice = readNumber("\nEnter movie number: ");

    if (choice < 1 || choice > movieCount)
    {
        cout << "Invalid movie number." << endl;
        return;
    }

    int index = choice - 1;
    string* selectedName=&movieNames[index];

    cout << "\n===== MOVIE DETAILS =====\n";
    cout << "Movie Name: " << *selectedName << endl;
    cout << "Genre: " << movieGenres[index] << endl;
    cout << "Duration: " << movieDurations[index]
         << " minutes" << endl;
}

// Feature 4: Add a new movie
void addMovie()
{
    if (movieCount >= MAX_MOVIES)
    {
        cout << "Movie list is full." << endl;
        return;
    }

    string name;
    string genre;

    cout << "\nEnter movie name: ";
    getline(cin, name);

    cout << "Enter movie genre: ";
    getline(cin, genre);

    int duration = readNumber("Enter duration in minutes: ");

    if (name.empty() || genre.empty() || duration <= 0)
    {
        cout << "Invalid information. Movie not added." << endl;
        return;
    }

    movieNames[movieCount] = name;
    movieGenres[movieCount] = genre;
    movieDurations[movieCount] = duration;

    movieShowtimes[movieCount][0] = "10:00 AM";
    movieShowtimes[movieCount][1] = "02:00 PM";
    movieShowtimes[movieCount][2] = "06:00 PM";

    showtimeCount[movieCount] = 3;

    movieCount++;

    saveMovies();

    cout << "Movie added successfully!" << endl;
}

// Feature 5: Update movie information
void updateMovie()
{
    displayAvailableMovies();

    int choice = readNumber("\nEnter movie number to update: ");

    if (choice < 1 || choice > movieCount)
    {
        cout << "Invalid movie number." << endl;
        return;
    }

    int index = choice - 1;

    string newName;
    string newGenre;

    cout << "Enter new movie name: ";
    getline(cin, newName);

    cout << "Enter new genre: ";
    getline(cin, newGenre);

    int newDuration =
        readNumber("Enter new duration in minutes: ");

    if (newName.empty() || newGenre.empty() || newDuration <= 0)
    {
        cout << "Invalid information. Update cancelled." << endl;
        return;
    }

    movieNames[index] = newName;
    movieGenres[index] = newGenre;
    movieDurations[index] = newDuration;

    saveMovies();

    cout << "Movie updated successfully!" << endl;
}

// Feature 6: Remove a movie
void removeMovie()
{
    displayAvailableMovies();

    int choice = readNumber("\nEnter movie number to remove: ");

    if (choice < 1 || choice > movieCount)
    {
        cout << "Invalid movie number." << endl;
        return;
    }

    int index = choice - 1;

    for (int i = index; i < movieCount - 1; i++)
    {
        movieNames[i] = movieNames[i + 1];
        movieGenres[i] = movieGenres[i + 1];
        movieDurations[i] = movieDurations[i + 1];

        showtimeCount[i] = showtimeCount[i + 1];

        for (int j = 0; j < showtimeCount[i]; j++)
        {
            movieShowtimes[i][j] = movieShowtimes[i + 1][j];
        }
    }

    movieCount--;

    saveMovies();

    cout << "Movie removed successfully!" << endl;
}

// Feature 7: Select a movie
int selectMovie()
{
    displayAvailableMovies();

    int choice = readNumber("\nEnter movie number to select: ");

    if (choice < 1 || choice > movieCount)
    {
        cout << "Invalid movie selection." << endl;
        return -1;
    }

    cout << "Selected Movie: " << movieNames[choice - 1] << endl;

    return choice - 1;
}

// Feature 8: Display showtimes of selected movie
void displayMovieShowtimes(int movieIndex)
{
    if (movieIndex < 0 || movieIndex >= movieCount)
    {
        cout << "Please select a movie first using Choice 7." << endl;
        return;
    }

    cout << "\nShowtimes for "
         << movieNames[movieIndex] << ":\n";

    for (int i = 0; i < showtimeCount[movieIndex]; i++)
    {
        cout << i + 1 << ". "
             << movieShowtimes[movieIndex][i] << endl;
    }
}

// Feature 9: Select a showtime
int selectShowtime(int movieIndex)
{
    if (movieIndex < 0 || movieIndex >= movieCount)
    {
        cout << "Please select a movie first using Choice 7." << endl;
        return -1;
    }

    displayMovieShowtimes(movieIndex);

    int choice = readNumber("\nEnter showtime number: ");

    if (choice < 1 || choice > showtimeCount[movieIndex])
    {
        cout << "Invalid showtime selection." << endl;
        return -1;
    }

    cout << "Selected Showtime: "
         << movieShowtimes[movieIndex][choice - 1] << endl;

    return choice - 1;
}

// Feature 10: Add a showtime
void addShowtime()
{
    int movieIndex = selectMovie();

    if (movieIndex == -1)
    {
        return;
    }

    if (showtimeCount[movieIndex] >= MAX_SHOWTIMES)
    {
        cout << "Maximum showtimes reached." << endl;
        return;
    }

    string newTime;

    cout << "Enter new showtime: ";
    getline(cin, newTime);

    if (newTime.empty())
    {
        cout << "Invalid showtime." << endl;
        return;
    }

    movieShowtimes[movieIndex][showtimeCount[movieIndex]] = newTime;

    showtimeCount[movieIndex]++;

    saveMovies();

    cout << "Showtime added successfully!" << endl;
}

// Feature 10: Update a showtime
void updateShowtime()
{
    int movieIndex = selectMovie();

    if (movieIndex == -1)
    {
        return;
    }

    displayMovieShowtimes(movieIndex);

    int choice = readNumber("\nEnter showtime number to update: ");

    if (choice < 1 || choice > showtimeCount[movieIndex])
    {
        cout << "Invalid showtime number." << endl;
        return;
    }

    string newTime;

    cout << "Enter new showtime: ";
    getline(cin, newTime);

    if (newTime.empty())
    {
        cout << "Invalid showtime." << endl;
        return;
    }

    movieShowtimes[movieIndex][choice - 1] = newTime;

    saveMovies();

    cout << "Showtime updated successfully!" << endl;
}

// Save movie information in a file
void saveMovies()
{
    ofstream file("movies.txt");

    if (!file)
    {
        cout << "File could not be opened." << endl;
        return;
    }

    file << "CINEVAULT_V2" << endl;
    file << movieCount << endl;

    for (int i = 0; i < movieCount; i++)
    {
        file << movieNames[i] << endl;
        file << movieGenres[i] << endl;
        file << movieDurations[i] << endl;
        file << showtimeCount[i] << endl;

        for (int j = 0; j < showtimeCount[i]; j++)
        {
            file << movieShowtimes[i][j] << endl;
        }
    }

    file.close();
}

// Load movie information from a file
void loadMovies()
{
    ifstream file("movies.txt");

    if (file)
    {
        string fileVersion;
        getline(file, fileVersion);

        if (fileVersion == "CINEVAULT_V2")
        {
            int savedCount;

            if (file >> savedCount &&
                savedCount >= 0 &&
                savedCount <= MAX_MOVIES)
            {
                file.ignore(1000, '\n');

                bool validData = true;
                movieCount = savedCount;

                for (int i = 0; i < movieCount; i++)
                {
                    getline(file, movieNames[i]);
                    getline(file, movieGenres[i]);

                    if (!(file >> movieDurations[i]))
                    {
                        validData = false;
                        break;
                    }

                    if (!(file >> showtimeCount[i]))
                    {
                        validData = false;
                        break;
                    }

                    file.ignore(1000, '\n');

                    if (movieDurations[i] <= 0 ||
                        showtimeCount[i] < 0 ||
                        showtimeCount[i] > MAX_SHOWTIMES)
                    {
                        validData = false;
                        break;
                    }

                    for (int j = 0; j < showtimeCount[i]; j++)
                    {
                        getline(file, movieShowtimes[i][j]);

                        if (!file)
                        {
                            validData = false;
                            break;
                        }
                    }

                    if (!validData)
                    {
                        break;
                    }
                }

                if (validData)
                {
                    file.close();
                    return;
                }
            }
        }

        file.close();
    }

    // Reset old or invalid file data to five default movies
    setDefaultMovies();
}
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


// Main Function

int main()
{
    int choice1;
bool loggedIn = false;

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
        cin >> choice1;

        switch(choice1)
        {
            case 1:
                registration();
                break;

            case 2:
                loggedIn = customerLogin();
                break;

            case 3:
                loggedIn = adminLogin();
        
                break;

            case 4:
                cout << "Thank you for using CINEVAULT!" << endl;
                return 0;

            default:
                cout << "Invalid Choice!" << endl;
        }

    } while(!loggedIn && choice1 != 4);

     loadMovies();

    int choice = -1;
    int selectedMovie = -1;

    while (choice != 0)
    {
        cout << "\n========== CINEVAULT ==========\n";

        cout << "1. Display Available Movies\n";
        cout << "2. Display Movie Names\n";
        cout << "3. Display Movie Details\n";
        cout << "4. Add New Movie\n";
        cout << "5. Update Movie Information\n";
        cout << "6. Remove Movie\n";
        cout << "7. Select a Movie\n";
        cout << "8. Display Movie Showtimes\n";
        cout << "9. Select a Showtime\n";
        cout << "10. Admin: Manage Showtimes\n";
        cout << "0. Exit\n";

        choice = readNumber("\nEnter your choice: ");

        switch (choice)
        {
            case 1:
                displayAvailableMovies();
                break;

            case 2:
                cout << "\n===== MOVIE NAMES =====\n";
                displayMovieNames(movieNames, movieCount);
                break;

            case 3:
                displayMovieDetails();
                break;

            case 4:
                addMovie();
                break;

            case 5:
                updateMovie();
                break;

            case 6:
                removeMovie();
                selectedMovie = -1;
                break;

            case 7:
                selectedMovie = selectMovie();
                break;

            case 8:
                displayMovieShowtimes(selectedMovie);
                break;

            case 9:
                selectShowtime(selectedMovie);
                break;

            case 10:
            {
                cout << "\n1. Add Showtime\n";
                cout << "2. Update Showtime\n";

                int adminChoice =
                    readNumber("Enter your choice: ");

                if (adminChoice == 1)
                {
                    addShowtime();
                }
                else if (adminChoice == 2)
                {
                    updateShowtime();
                }
                else
                {
                    cout << "Invalid choice." << endl;
                }

                break;
            }

            case 0:
                cout << "\nThank you for using CineVault!" << endl;
                return 0;

            default:
                cout << "\nInvalid choice. Please try again." << endl;
        }
    }

 //loadMovies();
    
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
                 int* selectedSeat = &totalSeats[rowIndex][columnIndex];

            if(*selectedSeat ==1){
                cout<<"Already Booked!"<<endl<<endl;
                 }  
    
            else if(*selectedSeat ==0){
                cout<<"Successfully Booked! "<<endl;
                TotalPrice = TotalPrice + ticketPrice;
                  cout<<"Total Price : "<< TotalPrice<<endl<<endl;
                  
                  *selectedSeat = 1;

                  BookedSeats[SuccessfullyBooked] = seatnum;
                  SuccessfullyBooked ++ ;

           
                 } 
            }
    
    }   

    if(SuccessfullyBooked ==0){
        cout<<"No Seats Were Successfully Booked! "<<endl;
        return 0;
    }

    cout<<"\n ======= Confirmation Message ========\n";
    cout<<"Total Seats Booked = "<< SuccessfullyBooked <<endl;
    cout<<"Total Price = "<<TotalPrice <<endl<<endl;




    cout<<"\n========= BOOKING SUCCESSFUL ===========\n\n";

    cout<<"\n============ DETAILS ============\n\n ";          //displaying booking records
    
    cout<< left << setw(20) << "Movie Name" << ": " <<movieNames[movieIndex]<<endl;
    cout<< left << setw(20) << " Timing" << " : " <<movieShowtimes[movieIndex][timeIndex]<<endl;
    cout<< left << setw(20) << " Total Seats Booked" <<" : " <<SuccessfullyBooked<<endl;
    
  for(int s=0;s<SuccessfullyBooked;s++){
                 cout<< left << setw(20) << " Seat Number" <<" : " <<BookedSeats[s]<<endl;
                     }

    cout<< left << setw(20) << " Total Price" <<" : " <<TotalPrice<<endl<<endl;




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


                                         //maintaining sequence
    for(int x=0;x<row;x++){
        for(int y=0;y<col;y++){ 

            if(totalSeats[x][y]==0){
                cout<<left<<setw(14)<<"[Available]   ";

            }else{
                cout<<left<<setw(14)<<"[Booked]   ";
            }
        } cout<<endl;
        }  cout<<endl;

        cout<<"\n ========= THANK YOU! =========\n";
    

    return 0;
}}