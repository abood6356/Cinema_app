#pragma once
// All program data in one place. Every screen receives an AppState& and never keeps its own copy.
// Same data and same start-up order as main() in cinema_app.cpp: sample data, then the saved files,
// then the seat maps are rebuilt from the active bookings.
//
// Note: the data files (movies.txt, ...) are read from the folder the program is RUN FROM,
// so everyone must run from the same working directory (see README.md).
#include "cinema_app.h"

struct AppState {
    booking bookings[MAX_BOOKINGS];
    int booking_count = 0;

    users allusers[MAX_USERS] = {
        { 1, 1, "admin", "admin123" },
        { 0, 2, "ahmed", "pass123" }
    };
    int user_count = 2;

    movie movies[MAX_MOVIES] = {
        { 1, "Inception", "Sci-Fi", 148, 700 },
        { 2, "The Dark Knight", "Action", 152, 500 },
        { 3, "Interstellar", "Sci-Fi", 169, 1500 }
    };
    int movie_count = 3;

    show shows[MAX_SHOWS] = {
        { 1, 1, 1, 1, 12, 2026, 14, 30 },
        { 2, 2, 2, 1, 12, 2026, 17, 0 },
        { 3, 3, 1, 1, 12, 2026, 19, 45 },
        { 4, 1, 3, 2, 12, 2026, 22, 15 }
    };
    int show_count = 4;

    AppState() {
        load_users(allusers, user_count);
        load_movies(movies, movie_count);
        load_shows(shows, show_count);
        load_bookings(bookings, booking_count);
        rebuild_seat_maps(shows, show_count, bookings, booking_count);
    }

    // Call after every successful change, as the console program does.
    void save_movies_file()   { save_movies(movies, movie_count); }
    void save_shows_file()    { save_shows(shows, show_count); }
    void save_users_file()    { save_users(allusers, user_count); }
    void save_bookings_file() { save_bookings(bookings, booking_count); }
    void save_all() { save_movies_file(); save_shows_file(); save_users_file(); save_bookings_file(); }
};
