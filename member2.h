#include <string>
using namespace std;


void displayAvailableMovies();
void displayMovieNames(string movies[], int size);
void displayMovieDetails();

void addMovie();
void updateMovie();
void removeMovie();

int selectMovie();
void displayMovieShowtimes(int movieIndex);
int selectShowtime(int movieIndex);

void addShowtime();
void updateShowtime();

void saveMovies();
void loadMovies();

extern string movieNames[100];
extern string movieShowtimes[100][5];