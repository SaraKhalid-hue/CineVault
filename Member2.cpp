
#include <iostream>
#include <string>
using namespace std;

// Function Declarations
void displayAvailableMovies();
void displayMovieNames(string movies[], int size);

// Function 1: Display Available Movies
void displayAvailableMovies()
{
    string movies[5] = {
        "Lord Of The Rings",
        "Harry Potter",
        "Avengers",
        "How To Train Your Dragon",
        "World War Z"
    };
    cout << "\n===== AVAILABLE MOVIES =====\n";

    displayMovieNames(movies, 5);
}
// Function 2: Display Movie Names
void displayMovieNames(string movies[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ". " << movies[i] << endl;
    }
}
int main()
{
    displayAvailableMovies();

    return 0;
}

