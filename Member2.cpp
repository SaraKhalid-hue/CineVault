#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

// Function declarations
void displayAvailableMovies();
void displayMovieNames(string movies[], int size);
void displayMovieDetails();
void addMovie();
void updateMovie();
void removeMovie();
int selectMovie();
void displayMovieShowtimes(int movieIndex);
void saveMovies();
void loadMovies();

// Maximum number of movies
const int MAX_MOVIES = 100;

// Arrays to store movie information
string movieNames[MAX_MOVIES];
string movieGenres[MAX_MOVIES];
int movieDurations[MAX_MOVIES];

// Three showtimes for each movie
string movieShowtimes[MAX_MOVIES][3];

int movieCount = 0;


// Function to take a valid integer from the user
int getIntegerInput(string message)
{
    string input;
    int number;
    stringstream ss;

    while (true)
    {
        cout << message;
        getline(cin, input);

        ss.clear();
        ss.str(input);

        if (ss >> number)
        {
            ss >> ws;

            if (ss.eof())
                return number;
        }

        cout << "Invalid input! Please enter a number.\n";
    }
}


// FEATURE 1: Display Available Movies
void displayAvailableMovies()
{
    cout << "\n========== AVAILABLE MOVIES ==========\n";

    if (movieCount == 0)
    {
        cout << "No movies available.\n";
        return;
    }

    displayMovieNames(movieNames, movieCount);
}


// FEATURE 2: Display Movie Names
void displayMovieNames(string movies[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ". " << movies[i] << endl;
    }
}


// FEATURE 3: Display Movie Details
void displayMovieDetails()
{
    cout << "\n========== MOVIE DETAILS ==========\n";

    if (movieCount == 0)
    {
        cout << "No movies available.\n";
        return;
    }

    for (int i = 0; i < movieCount; i++)
    {
        cout << "\nMovie Number: " << i + 1 << endl;
        cout << "Movie Name: " << movieNames[i] << endl;
        cout << "Genre: " << movieGenres[i] << endl;
        cout << "Duration: " << movieDurations[i] << " minutes" << endl;
    }
}


// FEATURE 4: Add New Movie
void addMovie()
{
    if (movieCount >= MAX_MOVIES)
    {
        cout << "\nMovie storage is full!\n";
        return;
    }

    cout << "\n========== ADD NEW MOVIE ==========\n";

    cout << "Enter movie name: ";
    getline(cin, movieNames[movieCount]);

    cout << "Enter movie genre: ";
    getline(cin, movieGenres[movieCount]);

    movieDurations[movieCount] =
        getIntegerInput("Enter movie duration in minutes: ");

    if (movieNames[movieCount].empty() ||
        movieGenres[movieCount].empty() ||
        movieDurations[movieCount] <= 0)
    {
        cout << "\nInvalid movie information! Movie not added.\n";
        return;
    }

    // Assigning sample showtimes
    movieShowtimes[movieCount][0] = "10:00 AM";
    movieShowtimes[movieCount][1] = "02:00 PM";
    movieShowtimes[movieCount][2] = "06:00 PM";

    movieCount++;

    saveMovies();

    cout << "\nMovie added successfully!\n";
}


// FEATURE 5: Update Movie Information
void updateMovie()
{
    if (movieCount == 0)
    {
        cout << "\nNo movies available to update.\n";
        return;
    }

    cout << "\n========== UPDATE MOVIE ==========\n";

    displayAvailableMovies();

    int movieNumber =
        getIntegerInput("\nEnter the movie number you want to update: ");

    if (movieNumber < 1 || movieNumber > movieCount)
    {
        cout << "\nInvalid movie number!\n";
        return;
    }

    int index = movieNumber - 1;

    cout << "\nEnter new movie name: ";
    string newName;
    getline(cin, newName);

    cout << "Enter new movie genre: ";
    string newGenre;
    getline(cin, newGenre);

    int newDuration =
        getIntegerInput("Enter new movie duration in minutes: ");

    if (newName.empty() || newGenre.empty() || newDuration <= 0)
    {
        cout << "\nInvalid information! Movie was not updated.\n";
        return;
    }

    movieNames[index] = newName;
    movieGenres[index] = newGenre;
    movieDurations[index] = newDuration;

    saveMovies();

    cout << "\nMovie updated successfully!\n";
}


// FEATURE 6: Remove Movie
void removeMovie()
{
    if (movieCount == 0)
    {
        cout << "\nNo movies available to remove.\n";
        return;
    }

    cout << "\n========== REMOVE MOVIE ==========\n";

    displayAvailableMovies();

    int movieNumber =
        getIntegerInput("\nEnter the movie number you want to remove: ");

    if (movieNumber < 1 || movieNumber > movieCount)
    {
        cout << "\nInvalid movie number!\n";
        return;
    }

    int index = movieNumber - 1;

    // Shifting movies one position to the left
    for (int i = index; i < movieCount - 1; i++)
    {
        movieNames[i] = movieNames[i + 1];
        movieGenres[i] = movieGenres[i + 1];
        movieDurations[i] = movieDurations[i + 1];

        for (int j = 0; j < 3; j++)
        {
            movieShowtimes[i][j] = movieShowtimes[i + 1][j];
        }
    }

    movieCount--;

    saveMovies();

    cout << "\nMovie removed successfully!\n";
}


// FEATURE 7: Select a Movie
int selectMovie()
{
    if (movieCount == 0)
    {
        cout << "\nNo movies available to select.\n";
        return -1;
    }

    cout << "\n========== SELECT A MOVIE ==========\n";

    displayAvailableMovies();

    int movieNumber =
        getIntegerInput("\nEnter the movie number you want to select: ");

    if (movieNumber < 1 || movieNumber > movieCount)
    {
        cout << "\nInvalid movie selection!\n";
        return -1;
    }

    int index = movieNumber - 1;

    cout << "\nYou selected: " << movieNames[index] << endl;

    return index;
}


// FEATURE 8: Display Movie Showtimes
void displayMovieShowtimes(int movieIndex)
{
    if (movieIndex < 0 || movieIndex >= movieCount)
    {
        cout << "\nInvalid movie selection!\n";
        return;
    }

    cout << "\n========== AVAILABLE SHOWTIMES ==========\n";

    cout << "Movie: " << movieNames[movieIndex] << endl;

    for (int i = 0; i < 3; i++)
    {
        cout << i + 1 << ". "
             << movieShowtimes[movieIndex][i] << endl;
    }
}


// Save movie information in a file
void saveMovies()
{
    ofstream file("movies.txt");

    if (!file)
    {
        cout << "\nError saving movie data!\n";
        return;
    }

    for (int i = 0; i < movieCount; i++)
    {
        file << movieNames[i] << endl;
        file << movieGenres[i] << endl;
        file << movieDurations[i] << endl;

        for (int j = 0; j < 3; j++)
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
        string durationLine;
        bool validData = true;

        while (movieCount < MAX_MOVIES)
        {
            string name, genre;
            int duration;

            if (!getline(file, name))
                break;

            if (!getline(file, genre) ||
                !getline(file, durationLine))
            {
                validData = false;
                break;
            }

            stringstream ss(durationLine);

            if (!(ss >> duration) || duration <= 0)
            {
                validData = false;
                break;
            }

            string times[3];

            for (int j = 0; j < 3; j++)
            {
                if (!getline(file, times[j]))
                {
                    validData = false;
                    break;
                }
            }

            if (!validData)
                break;

            movieNames[movieCount] = name;
            movieGenres[movieCount] = genre;
            movieDurations[movieCount] = duration;

            for (int j = 0; j < 3; j++)
            {
                movieShowtimes[movieCount][j] = times[j];
            }

            movieCount++;
        }

        file.close();

        if (validData && movieCount > 0)
        {
            return;
        }

        // If the file contains incomplete data, start with defaults
        movieCount = 0;
    }

    // Default movies if no saved data exists
    movieNames[0] = "Lord Of The Rings";
    movieGenres[0] = "Fantasy";
    movieDurations[0] = 178;

    movieNames[1] = "Harry Potter";
    movieGenres[1] = "Fantasy";
    movieDurations[1] = 152;

    movieNames[2] = "Avengers";
    movieGenres[2] = "Action";
    movieDurations[2] = 143;

    movieNames[3] = "How To Train Your Dragon";
    movieGenres[3] = "Animation";
    movieDurations[3] = 98;

    movieNames[4] = "World War Z";
    movieGenres[4] = "Horror";
    movieDurations[4] = 116;

    for (int i = 0; i < 5; i++)
    {
        movieShowtimes[i][0] = "10:00 AM";
        movieShowtimes[i][1] = "02:00 PM";
        movieShowtimes[i][2] = "06:00 PM";
    }

    movieCount = 5;

    saveMovies();
}


// MAIN FUNCTION: Testing Movie Management Features
int main()
{
    loadMovies();

    // Feature 1 and 2
    displayAvailableMovies();

    // Feature 3
    displayMovieDetails();

    // Feature 4
    addMovie();

    // Display updated list after adding
    displayAvailableMovies();

    // Feature 5
    updateMovie();

    // Display updated details
    displayMovieDetails();

    // Feature 6
    removeMovie();

    // Display updated list after removing
    displayAvailableMovies();

    // Feature 7
    int selectedMovie = selectMovie();

    // Feature 8
    if (selectedMovie != -1)
    {
        displayMovieShowtimes(selectedMovie);
    }

    return 0;
}
