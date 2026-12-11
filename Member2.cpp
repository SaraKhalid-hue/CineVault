
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "member2.h"

using namespace std;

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
void displayMovieNames(string movies[], int size)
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

    cout << "\n===== MOVIE DETAILS =====\n";
    cout << "Movie Name: " << movieNames[index] << endl;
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

// Main function for testing
int main()
{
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
                break;

            default:
                cout << "\nInvalid choice. Please try again." << endl;
        }
    }

    return 0;
}
