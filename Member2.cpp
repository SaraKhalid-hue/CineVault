
#include <iostream>
#include <string>
#include <fstream>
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
int selectShowtime(int movieIndex);
void saveMovies();
void loadMovies();

// Arrays
const int MAX_MOVIES = 100;

string movieNames[MAX_MOVIES];
string movieGenres[MAX_MOVIES];
int movieDurations[MAX_MOVIES];
string movieShowtimes[MAX_MOVIES][3];

int movieCount = 0;


// FEATURE 1: Display Available Movies
void displayAvailableMovies()
{
    cout << "\n===== AVAILABLE MOVIES =====\n";

    if (movieCount == 0)
    {
        cout << "No movies available!\n";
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
    cout << "\n===== MOVIE DETAILS =====\n";

    for (int i = 0; i < movieCount; i++)
    {
        cout << "\nMovie Number: " << i + 1 << endl;
        cout << "Name: " << movieNames[i] << endl;
        cout << "Genre: " << movieGenres[i] << endl;
        cout << "Duration: " << movieDurations[i] << " minutes\n";
    }
}


// FEATURE 4: Add New Movie
void addMovie()
{
    if (movieCount >= MAX_MOVIES)
    {
        cout << "Movie list is full!\n";
        return;
    }

    cout << "\n===== ADD NEW MOVIE =====\n";

    cout << "Enter movie name: ";
    getline(cin, movieNames[movieCount]);

    cout << "Enter movie genre: ";
    getline(cin, movieGenres[movieCount]);

    cout << "Enter movie duration: ";
    cin >> movieDurations[movieCount];
    cin.ignore(1000, '\n');

    if (movieNames[movieCount] == "" ||
        movieGenres[movieCount] == "" ||
        movieDurations[movieCount] <= 0)
    {
        cout << "Invalid information! Movie not added.\n";
        return;
    }

    movieShowtimes[movieCount][0] = "10:00 AM";
    movieShowtimes[movieCount][1] = "02:00 PM";
    movieShowtimes[movieCount][2] = "06:00 PM";

    movieCount++;

    saveMovies();

    cout << "Movie added successfully!\n";
}


// FEATURE 5: Update Movie Information
void updateMovie()
{
    if (movieCount == 0)
    {
        cout << "No movies available!\n";
        return;
    }

    cout << "\n===== UPDATE MOVIE =====\n";
    displayAvailableMovies();

    int number;

    cout << "Enter movie number to update: ";
    cin >> number;
    cin.ignore(1000, '\n');

    if (number < 1 || number > movieCount)
    {
        cout << "Invalid movie number!\n";
        return;
    }

    int index = number - 1;

    cout << "Enter new movie name: ";
    getline(cin, movieNames[index]);

    cout << "Enter new genre: ";
    getline(cin, movieGenres[index]);

    cout << "Enter new duration: ";
    cin >> movieDurations[index];
    cin.ignore(1000, '\n');

    if (movieNames[index] == "" ||
        movieGenres[index] == "" ||
        movieDurations[index] <= 0)
    {
        cout << "Invalid information!\n";
        return;
    }

    saveMovies();

    cout << "Movie updated successfully!\n";
}


// FEATURE 6: Remove Movie
void removeMovie()
{
    if (movieCount == 0)
    {
        cout << "No movies available!\n";
        return;
    }

    cout << "\n===== REMOVE MOVIE =====\n";
    displayAvailableMovies();

    int number;

    cout << "Enter movie number to remove: ";
    cin >> number;
    cin.ignore(1000, '\n');

    if (number < 1 || number > movieCount)
    {
        cout << "Invalid movie number!\n";
        return;
    }

    int index = number - 1;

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

    cout << "Movie removed successfully!\n";
}


// FEATURE 7: Select a Movie
int selectMovie()
{
    if (movieCount == 0)
    {
        cout << "No movies available!\n";
        return -1;
    }

    cout << "\n===== SELECT A MOVIE =====\n";
    displayAvailableMovies();

    int number;

    cout << "Enter movie number: ";
    cin >> number;
    cin.ignore(1000, '\n');

    if (number < 1 || number > movieCount)
    {
        cout << "Invalid selection!\n";
        return -1;
    }

    int index = number - 1;

    cout << "\nSelected Movie: " << movieNames[index] << endl;

    return index;
}


// FEATURE 8: Display Movie Showtimes
void displayMovieShowtimes(int movieIndex)
{
    if (movieIndex < 0 || movieIndex >= movieCount)
    {
        cout << "Invalid movie selection!\n";
        return;
    }

    cout << "\n===== AVAILABLE SHOWTIMES =====\n";

    cout << "Movie: " << movieNames[movieIndex] << endl;

    for (int i = 0; i < 3; i++)
    {
        cout << i + 1 << ". "
             << movieShowtimes[movieIndex][i] << endl;
    }
}


// FEATURE 9: Select a Showtime
int selectShowtime(int movieIndex)
{
    if (movieIndex < 0 || movieIndex >= movieCount)
    {
        cout << "Invalid movie selection!\n";
        return -1;
    }

    int choice;

    cout << "\nEnter showtime number: ";
    cin >> choice;
    cin.ignore(1000, '\n');

    if (choice < 1 || choice > 3)
    {
        cout << "Invalid showtime selection!\n";
        return -1;
    }

    int index = choice - 1;

    cout << "\n===== YOUR SELECTION =====\n";
    cout << "Movie: " << movieNames[movieIndex] << endl;
    cout << "Showtime: " << movieShowtimes[movieIndex][index] << endl;

    return index;
}


// Save Movies in File
void saveMovies()
{
    ofstream file("movies.txt");

    if (!file)
    {
        cout << "Error saving file!\n";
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


// Load Movies from File
void loadMovies()
{
    ifstream file("movies.txt");

    if (file)
    {
        while (movieCount < MAX_MOVIES)
        {
            string name, genre;
            int duration;

            if (!getline(file, name))
                break;

            if (!getline(file, genre))
                break;

            if (!(file >> duration))
                break;

            file.ignore(1000, '\n');

            string times[3];
            bool correct = true;

            for (int j = 0; j < 3; j++)
            {
                if (!getline(file, times[j]))
                {
                    correct = false;
                    break;
                }
            }

            if (!correct)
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
    }

    if (movieCount > 0)
        return;

    // Five Default Movies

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


// MAIN FUNCTION FOR TESTING
int main()
{
    loadMovies();

    displayAvailableMovies();

    displayMovieDetails();

    addMovie();

    displayAvailableMovies();

    updateMovie();

    displayMovieDetails();

    removeMovie();

    displayAvailableMovies();

    int selectedMovie = selectMovie();

    if (selectedMovie != -1)
    {
        displayMovieShowtimes(selectedMovie);

        selectShowtime(selectedMovie);
    }

    return 0;
}
