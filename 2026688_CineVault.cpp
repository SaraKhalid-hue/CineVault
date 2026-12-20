#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std;

void saveMovies();

void registration()
{
    string name, username, password;

    cout << "\n===== CUSTOMER REGISTRATION =====\n";

    cout << "Enter your name: ";
    cin.ignore();                    //avoid garbage value 
    getline(cin, name);              //to get complete line with spaces

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    ofstream customerFile("customers.txt", ios::app);

    if (customerFile.is_open())
    {
     customerFile << name << endl;
     customerFile << username << endl;
     customerFile << password << endl;
     customerFile.close();
cout << "\nRegistration Successful!\n";
    }
    else
    {
 cout << "\nError opening file!\n";
    }
}
bool customerLogin(){
 string username, password;
    string savedName, savedUsername, savedPassword;

    bool found = false;

    cout << "\n===== CUSTOMER LOGIN =====\n";

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    ifstream customerFile("customers.txt");         //file handling (read from file)

    if (customerFile.is_open()){
while (getline(customerFile, savedName) &&
         getline(customerFile, savedUsername) &&
        getline(customerFile, savedPassword))
        {
 if (username == savedUsername &&
    password == savedPassword)
    {
     found = true;
     break;
      }
    }

        customerFile.close();       //file close
                                            
        if (found)
        {
         cout << "\nLogin Successful!\n";
        cout << "Welcome to CineVault!\n";
            return true;
        }
        else
        {
            cout << "\nInvalid Username or Password!\n";
            return false;
        }
    }
    else
    {
        cout << "\nNo customer records found!\n";
        return false;
    }
}

bool adminLogin(){

    string adminUsername, adminPassword;

    cout << "\n===== ADMIN LOGIN =====\n";

    cout << "Enter admin username: ";
    cin >> adminUsername;

    cout << "Enter admin password: ";
    cin >> adminPassword;

    if (adminUsername == "admin123" &&
        adminPassword == "admin786")
    {
        cout << "\nAdmin Login Successful!\n";
        return true;
    }
    else
    {
        cout << "\nInvalid Admin Details!\n";
        return false;          //registeration ends
    }
}

const int MAX_MOVIES = 100;             //movie management start
const int MAX_SHOWTIMES = 5;

string movieNames[MAX_MOVIES];
string movieGenres[MAX_MOVIES];
int movieDurations[MAX_MOVIES];

string movieShowtimes[MAX_MOVIES][MAX_SHOWTIMES];
int showtimeCount[MAX_MOVIES];

int movieCount = 0;

int readNumber(string message)
{
    string input;
    int number;
    cout << message;
    getline(cin, input);

    stringstream ss(input);
    if (ss >> number)
    {
        return number;
    }
    return -1;
}

void setDefaultMovies()                //default movies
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

void displayAvailableMovies()       //function to display available movies
{
    cout << "\n===== AVAILABLE MOVIES =====\n";

    for (int i=0; i<movieCount; i++)
    {
        cout <<i+1<<". "<< movieNames[i] << endl;
    }
}

void displayMovieNames(string movies[], int size)     //function to display movie name
{
    for (int i=0; i<size; i++)
    {
        cout << i+1<< ". " << movies[i] << endl;
    }
}

void displayMovieDetails()
{                                        //function to display available movies
    displayAvailableMovies();

    int choice = readNumber("\nEnter movie number: ");

    if (choice < 1 || choice > movieCount)
    {
        cout << "Invalid movie number.\n";
        return;
    }

    int index = choice - 1;

    cout << "\n===== MOVIE DETAILS =====\n";
    cout << "Movie Name: " << movieNames[index] << endl;
    cout << "Genre: " << movieGenres[index] << endl;
    cout << "Duration: " << movieDurations[index]<< " minutes" << endl;
}

void addMovie()             //function to add movie
{
    if (movieCount >= MAX_MOVIES)
    {
        cout << "Movie list is full.\n";
        return;
    }
    string name, genre;

    cout << "\nEnter movie name: ";
    getline(cin, name);

    cout << "Enter movie genre: ";
    getline(cin, genre);

    int duration = readNumber("Enter duration in minutes: ");

    if (name.empty() || genre.empty() || duration <= 0)
    {
        cout << "Information is Invalid! Movie is not added.\n";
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

    cout << "Movie added successfully!\n";
}

void updateMovie()
{
    displayAvailableMovies();        //update movie by admin

    int choice = readNumber("\nEnter movie number to update: ");

    if (choice < 1 || choice > movieCount)
    {
        cout << "Invalid movie number.\n";
        return;
    }

    int index = choice - 1;

    string newName, newGenre;

    cout << "Enter new movie name: ";
    getline(cin, newName);

    cout << "Enter new genre: ";
    getline(cin, newGenre);

    int newDuration =
        readNumber("Enter new duration in minutes: ");

    if (newName.empty() || newGenre.empty() || newDuration <= 0)
    {
        cout << "Invalid information. Update cancelled.\n";
        return;
    }

    movieNames[index] = newName;
    movieGenres[index] = newGenre;
    movieDurations[index] = newDuration;

    saveMovies();

    cout << "Movie updated successfully!\n";
}

void removeMovie()
{                                  //removal of movies by admin
    displayAvailableMovies();

    int choice = readNumber("\nEnter movie number to remove: ");

    if (choice < 1 || choice > movieCount)
    {
        cout << "Invalid movie number.\n";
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

    cout << "Movie removed successfully!\n";
}

int selectMovie()              //movie selection
{
    displayAvailableMovies();

    int choice = readNumber("\nEnter movie number to select: ");

    if (choice < 1 || choice > movieCount)
    {
        cout << "Invalid movie selection! " <<endl;
        return -1;
    }

    cout << "Selected Movie: " << movieNames[choice - 1] << endl;
    return choice - 1;
}

void displayMovieShowtimes(int movieIndex)     //function to display movie timing
{
    if (movieIndex < 0 || movieIndex >= movieCount)
    {
        cout << "Please select a movie first.\n";
        return;
    }

    cout << "\nShowtimes for "<< movieNames[movieIndex] << ":\n";

    for (int i = 0; i < showtimeCount[movieIndex]; i++)
    {
        cout<<i+1 << ". " << movieShowtimes[movieIndex][i] << endl;
    }
}

int selectShowtime(int movieIndex)         //time selection
{
    if (movieIndex < 0 || movieIndex >= movieCount)
    {
        cout << "Please select a movie first."<<endl;
        return -1;
    }

    displayMovieShowtimes(movieIndex);

    int choice = readNumber("\nEnter showtime number: ");
    if (choice < 1 || choice > showtimeCount[movieIndex])
    {
        cout << "Invalid showtime selection.\n";
        return -1;
    }
    cout << "Selected Showtime: " << movieShowtimes[movieIndex][choice - 1] << endl;
    return choice - 1;
}

void addShowtime()   //showtime management by admin
{
    int movieIndex = selectMovie();
    if (movieIndex == -1)
    {
        return;
    }
    if (showtimeCount[movieIndex] >= MAX_SHOWTIMES)
    {
        cout << "Maximum showtimes reached.\n";
        return;
    }

    string newTime;

    cout << "Enter new showtime: ";
    getline(cin, newTime);

    if (newTime.empty())
    {
        cout << "Invalid showtime."<<endl;
        return;
    }

    movieShowtimes[movieIndex][showtimeCount[movieIndex]] = newTime;
    showtimeCount[movieIndex]++;
    saveMovies();
    cout << "Showtime added successfully!"<<endl;
}

void updateShowtime()      //function to update showtime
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
        cout << "Invalid showtime number.\n";
        return;
    }
    string newTime;
    cout << "Enter new showtime: ";
    getline(cin, newTime);

    if (newTime.empty())
    {
        cout << "Invalid showtime.\n";
        return;
    }
    movieShowtimes[movieIndex][choice - 1] = newTime;
    saveMovies();

    cout << "Showtime updated successfully!\n";
}

void saveMovies()         //saving movies
{
    ofstream file("movies.txt");
    if (!file.is_open())
    {
        cout << "File could not be opened.\n";
        return;
    }

    file << "CINEVAULT" << endl;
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

    file.close();          //file is closed!
}

void loadMovies()
{
    ifstream file("movies.txt");

    if (file.is_open())
    {
        string fileVersion;
        getline(file, fileVersion);

if (fileVersion == "CINEVAULT")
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
    { break;
     }
    }

if (validData)
     {
     file.close();
     return;
     }
     }
  }

     file.close();      //file has been closed
    }

    setDefaultMovies();
}

// ================= DISPLAY BOOKING RECORDS =================

void displayBookingRecords()
{
    ifstream savedRecord("BookingDetails.txt");
    string details;

    if (savedRecord.is_open())
    {
        while (getline(savedRecord, details))
        {
            cout << details << endl;
        }
        savedRecord.close();
    }
    else
    {
        cout << "Unable To Open Booking Records!\n";
    }
}

// ================= TICKET BOOKING =================

void bookTickets(int movieIndex, int timeIndex)
{
    int seatnum;
    int Seats;

    const int row = 5;
    const int col = 10;

    int totalSeats[row][col] = {};

    int ticketPrice = 1000;
    int TotalPrice = 0;

    int BookedSeats[50];
    int SuccessfullyBooked = 0;

    cout << "\n====== CINEMA TICKET BOOKING SYSTEM ======\n\n";

    // Display all seats

    for (int x = 0; x < row; x++)
    {
        for (int y = 0; y < col; y++)
        {
            cout << "[A] ";
            cout << "[" << setw(2) << x * col + y + 1 << "] ";
        }

        cout << endl;
    }

    cout << "\nHow many seats do you want to book? ";

    if (!(cin >> Seats))
    {
        cout << "Invalid input!\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    if (Seats < 1 || Seats > 50)
    {
        cout << "Invalid number of seats!\n";
        return;
    }

    // Select seats

    for (int x = 0; x < Seats; x++)
    {
        cout << "\nSelect seat number: ";

        if (!(cin >> seatnum))
        {
            cout << "Invalid seat input!\n";
            cin.clear();
            cin.ignore();
            return;
        }

        if (seatnum < 1 || seatnum > 50)
        {
            cout << "Seat not available!\n";
        }
        else
        {
            int rowIndex = (seatnum - 1) / col;
            int columnIndex = (seatnum - 1) % col;

            if (totalSeats[rowIndex][columnIndex] == 1)
            {
                cout << "This seat is already selected!\n";
            }
            else
            {
                cout << "Seat successfully booked!\n";

                totalSeats[rowIndex][columnIndex] = 1;

                BookedSeats[SuccessfullyBooked] = seatnum;

                SuccessfullyBooked++;

                TotalPrice = TotalPrice + ticketPrice;

                cout << "Current Total Price: "
                     << TotalPrice << endl;
            }
        }
    }

    if (SuccessfullyBooked == 0)
    {
        cout << "\nNo seats were booked!\n";
        return;
    }

    // Display booking details

    cout << "\n========== BOOKING SUCCESSFUL ==========\n";

    cout << "\nMovie Name: "
         << movieNames[movieIndex] << endl;

    cout << "Showtime: "
         << movieShowtimes[movieIndex][timeIndex] << endl;

    cout << "Total Seats Booked: "
         << SuccessfullyBooked << endl;

    cout << "Booked Seat Numbers: ";

    for (int s = 0; s < SuccessfullyBooked; s++)
    {
        cout << BookedSeats[s] << " ";
    }

    cout << "\nTotal Price: "
         << TotalPrice << endl;

    // Save booking details in file

    ofstream Record("BookingDetails.txt", ios::app);

    if (Record.is_open())
    {
        Record << "Movie Name: "<< movieNames[movieIndex] << endl;

        Record << "Movie Timing: " << movieShowtimes[movieIndex][timeIndex] << endl;

        Record << "Number Of Seats Booked: "<< SuccessfullyBooked << endl;

        Record << "Seat Numbers: ";

        for (int s = 0; s < SuccessfullyBooked; s++)
        {
            Record << BookedSeats[s] << " ";
        }

        Record << endl;

        Record << "Total Price: "
               << TotalPrice << endl;

        Record << "====================================" << endl;

        Record.close();          //file has been closed

        cout << "\nBooking record saved successfully!\n";
    }
    else
    {
        cout << "\nUnable to save booking record!\n";
    }

    // Display final seat status

    cout << "\n========== FINAL SEAT STATUS ==========\n";

    for (int x = 0; x < row; x++)
    {
        for (int y = 0; y < col; y++)
        {
            if (totalSeats[x][y] == 0)
            {
                cout << "[Available] ";
            }
            else
            {
                cout << "[Booked] ";
            }
        }

        cout << endl;
    }
}

int main()
{                                    //main has been started finally!
    int choice1;
    bool loginSuccessful = false;
    bool customer = false;

    // Load movie information
    loadMovies();

    // Login menu
    while (!loginSuccessful)
    {
        cout << "\n================================\n";
        cout << "          CINEVAULT             \n";
        cout << "================================\n";
        cout << "1. Customer Registration\n";
        cout << "2. Customer Login\n";
        cout << "3. Admin Login\n";
        cout << "4. Exit\n";
        cout << "\nEnter your choice: ";

        if (!(cin >> choice1))
        {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice1)
        {
            case 1:
                registration();
                break;

            case 2:
                customer = customerLogin();
                if (customer)
                {
                    loginSuccessful = true;
                }
                break;

            case 3:
                loginSuccessful = adminLogin();
                customer = false;
                break;

            case 4:
                cout << "\nThank you for using CineVault!\n";
                return 0;

            default:
                cout << "\nInvalid choice!\n";
        }
    }
    cin.ignore();

    if (customer)
    {
        cout << "\n========== MOVIE SELECTION ==========\n";

        int movieIndex = selectMovie();
        if (movieIndex == -1)
        {
            cout << "Booking cancelled. Invalid movie selection.\n";
            return 0;
        }

        int timeIndex = selectShowtime(movieIndex);
        if (timeIndex == -1)
        {
            cout << "Booking cancelled. Invalid showtime selection.\n";
            return 0;
        }

        bookTickets(movieIndex, timeIndex);

        cout << "\nThank you for using CineVault!\n";
        return 0;
    }

    // movie management menu for admin only
    int choice = -1;

    while (choice != 0)
    {
        cout << "\n========== CINEVAULT ADMIN MENU ==========\n";
        cout << "1. Display Available Movies\n";
        cout << "2. Display Movie Names\n";
        cout << "3. Display Movie Details\n";
        cout << "4. Add New Movie\n";
        cout << "5. Update Movie Information\n";
        cout << "6. Remove Movie\n";
        cout << "7. Select a Movie\n";
        cout << "8. Display Movie Showtimes\n";
        cout << "9. Select a Showtime\n";
        cout << "10. Manage Showtimes\n";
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
                break;

            case 7:
            {
                selectMovie();
                break;
            }

            case 8:
            {
                int movieIndex = selectMovie();
                if (movieIndex != -1)
                {
                    displayMovieShowtimes(movieIndex);
                }
                break;
            }

            case 9:
            {
                int movieIndex = selectMovie();
                if (movieIndex != -1)
                {
                    selectShowtime(movieIndex);
                }
                break;
            }

            case 10:
            {
                cout << "\n1. Add Showtime\n";
                cout << "2. Update Showtime\n";
                int adminChoice = readNumber("\nEnter your choice: ");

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
                    cout << "Invalid choice!\n";
                }
                break;
            }

            case 0:
                cout << "\nThank you for using CineVault!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }
    }

    return 0;
}