
#include <iostream>
#include <string>
using namespace std;

// Function declarations
void displayAvailableMovies();
void displayMovieNames(string movies[], int size);
void displayMovieDetails();
void addMovie();

// Maximum number of movies
const int MAX_MOVIES = 100;

// Movie information arrays
string movieNames[MAX_MOVIES] = {
    "Lord Of The Rings",
    "Harry Potter",
    "Avengers",
    "How To Train Your Dragon",
    "World War Z"
};

string movieGenres[MAX_MOVIES] = {
    "Fantasy",
    "Fantasy",
    "Action",
    "Animation",
    "Horror"
};

int movieDurations[MAX_MOVIES] = {
    178, 152, 143, 98, 116
};

int movieCount = 5;
// Function 1: Display Available Movies
void displayAvailableMovies()
{
    cout << "\n===== AVAILABLE MOVIES =====\n";

    displayMovieNames(movieNames, movieCount);
}
// Function 2: Display Movie Names
void displayMovieNames(string movies[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ". " << movies[i] << endl;
    }
}
// Function 3: Display Movie Details
void displayMovieDetails()
{
    cout << "\n===== MOVIE DETAILS =====\n";

    for (int i = 0; i < movieCount; i++)
    {
        cout << "\nMovie Number: " << i + 1 << endl;
        cout << "Movie Name: " << movieNames[i] << endl;
        cout << "Genre: " << movieGenres[i] << endl;
        cout << "Duration: " << movieDurations[i]
             << " minutes" << endl;
    }
}
// Function 4: Add New Movie
void addMovie()
{
    if (movieCount >= MAX_MOVIES)
    {
        cout << "Movie list is full!" << endl;
        return;
    }

    cout << "\n===== ADD NEW MOVIE =====\n";

    cout << "Enter movie name: ";
    getline(cin, movieNames[movieCount]);

    cout << "Enter movie genre: ";
    getline(cin, movieGenres[movieCount]);

    cout << "Enter movie duration in minutes: ";
    cin >> movieDurations[movieCount];

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Please enter numbers only!" << endl;
        return;
    }

    if (movieDurations[movieCount] <= 0)
    {
        cout << "Duration must be positive!" << endl;
        return;
    }

    cin.ignore(1000, '\n');

    movieCount++;

    cout << "\nMovie added successfully!" << endl;
}


// Temporary main function for testing
int main()
{
    displayAvailableMovies();

    displayMovieDetails();

    addMovie();

    displayAvailableMovies();

    displayMovieDetails();

    return 0;
}
//cinevault
