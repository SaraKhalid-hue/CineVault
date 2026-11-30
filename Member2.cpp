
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
void saveMovies();
void loadMovies();

// Maximum number of movies
const int MAX_MOVIES = 100;

// Movie information
string movieNames[MAX_MOVIES];
string movieGenres[MAX_MOVIES];
int movieDurations[MAX_MOVIES];

int movieCount = 0;


// 1. Display available movies
void displayAvailableMovies()
{
    cout << "\n===== AVAILABLE MOVIES =====\n";

    displayMovieNames(movieNames, movieCount);
}


// 2. Display movie names
void displayMovieNames(string movies[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ". " << movies[i] << endl;
    }
}


// 3. Display movie details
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


// 4. Add a new movie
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
        cin.ignore(1000, '\n');
        cout << "Duration must be positive!" << endl;
        return;
    }

    cin.ignore(1000, '\n');

    movieCount++;

    saveMovies();

    cout << "Movie added successfully!" << endl;
}


// 5. Update an existing movie
void updateMovie()
{
    if (movieCount == 0)
    {
        cout << "No movies available to update!" << endl;
        return;
    }

    displayAvailableMovies();

    int movieNumber;

    cout << "\nEnter the movie number you want to update: ";
    cin >> movieNumber;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a valid number!" << endl;
        return;
    }

    cin.ignore(1000, '\n');

    if (movieNumber < 1 || movieNumber > movieCount)
    {
        cout << "Invalid movie number!" << endl;
        return;
    }

    int index = movieNumber - 1;

    string newName;
    string newGenre;
    int newDuration;

    cout << "Enter new movie name: ";
    getline(cin, newName);

    cout << "Enter new genre: ";
    getline(cin, newGenre);

    cout << "Enter new duration: ";
    cin >> newDuration;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter numbers only!" << endl;
        return;
    }

    if (newDuration <= 0)
    {
        cin.ignore(1000, '\n');
        cout << "Duration must be positive!" << endl;
        return;
    }

    cin.ignore(1000, '\n');

    movieNames[index] = newName;
    movieGenres[index] = newGenre;
    movieDurations[index] = newDuration;

    saveMovies();

    cout << "Movie updated successfully!" << endl;
}


// 6. Remove an existing movie
void removeMovie()
{
    if (movieCount == 0)
    {
        cout << "No movies available to remove!" << endl;
        return;
    }

    displayAvailableMovies();

    int movieNumber;

    cout << "\nEnter the movie number you want to remove: ";
    cin >> movieNumber;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a valid number!" << endl;
        return;
    }

    cin.ignore(1000, '\n');

    if (movieNumber < 1 || movieNumber > movieCount)
    {
        cout << "Invalid movie number!" << endl;
        return;
    }

    int index = movieNumber - 1;

    for (int i = index; i < movieCount - 1; i++)
    {
        movieNames[i] = movieNames[i + 1];
        movieGenres[i] = movieGenres[i + 1];
        movieDurations[i] = movieDurations[i + 1];
    }

    movieCount--;

    saveMovies();

    cout << "Movie removed successfully!" << endl;
}


// 7. Save movies in a file
void saveMovies()
{
    ofstream file("movies.txt");

    if (!file)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    for (int i = 0; i < movieCount; i++)
    {
        file << movieNames[i] << endl;
        file << movieGenres[i] << endl;
        file << movieDurations[i] << endl;
    }

    file.close();

    cout << "Movie data saved successfully!" << endl;
}


// 8. Load movies from a file
void loadMovies()
{
    ifstream file("movies.txt");

    if (!file)
    {
        // First run: use the original five movies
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

        movieCount = 5;

        saveMovies();
        return;
    }

    movieCount = 0;

    while (movieCount < MAX_MOVIES &&
           getline(file, movieNames[movieCount]) &&
           getline(file, movieGenres[movieCount]) &&
           (file >> movieDurations[movieCount]))
    {
        file.ignore(1000, '\n');
        movieCount++;
    }

    file.close();
}


// 9. Main function (for testing)
int main()
{
    loadMovies();

    displayAvailableMovies();

    displayMovieDetails();

    addMovie();

    displayAvailableMovies();

    displayMovieDetails();

    updateMovie();

    displayMovieDetails();

    removeMovie();

    displayAvailableMovies();

    displayMovieDetails();

    return 0;
}

