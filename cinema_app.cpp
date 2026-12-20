#include "cinema_app.h"
using namespace std;

const int MAX_LOGIN_ATTEMPTS = 3;   // wrong-credential retries before giving up

int main()
{
    booking bookings[MAX_BOOKINGS];

    int booking_count = 0;

    users allusers[MAX_USERS] = {
        { 1, 1, "admin", "admin123" },     // Admin account (user_type = 1)
        { 0, 2, "ahmed", "pass123" }       // Customer account (user_type = 0)
    };

    int user_count = 2;

    movie movies[MAX_MOVIES] = {
        { 1, "Inception", "Sci-Fi", 148, 700 },
        { 2, "The Dark Knight", "Action", 152, 500 },
        { 3, "Interstellar", "Sci-Fi", 169, 1500 }
    };

    int movie_count = 3;

    show shows[MAX_SHOWS] = {
    { 1, 1, 1, 1, 12, 2026, 14, 30 }, // Show 1: Inception, Hall 1 on 01/12/2026 at 14:30
    { 2, 2, 2, 1, 12, 2026, 17, 0 },  // Show 2: The Dark Knight, Hall 2 on 01/12/2026 at 17:00
    { 3, 3, 1, 1, 12, 2026, 19, 45 }, // Show 3: Interstellar, Hall 1 on 01/12/2026 at 19:45
    { 4, 1, 3, 2, 12, 2026, 22, 15 }  // Show 4: Inception, Hall 3 on 02/12/2026 at 22:15
    };

    int show_count = 4;

    // Load saved data; if a file is missing, the sample data above is kept.
    load_users(allusers, user_count);
    load_movies(movies, movie_count);
    load_shows(shows, show_count);
    load_bookings(bookings, booking_count);

    // Rebuild seat maps so seats from active bookings stay booked.
    rebuild_seat_maps(shows, show_count, bookings, booking_count);

    while (true) {
        int choice = start_screen();

        if (choice == 0) {
            break;  // Exit chosen on the start screen
        }

        if (choice == 1) {
            // ----- Admin: the dashboard opens only after a successful login -----
            int admin_index = -1;
            for (int attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS && admin_index == -1; attempt++) {
                admin_index = login_console(allusers, user_count, true);
                if (admin_index == -1 && attempt < MAX_LOGIN_ATTEMPTS) {
                    cout << "Attempt " << attempt << " of " << MAX_LOGIN_ATTEMPTS << " failed.\n";
                }
            }

            if (admin_index != -1) {
                admin_dashboard(movies, movie_count, shows, show_count, bookings, booking_count);
            }
            else {
                cout << "\nToo many failed login attempts.\n";
            }
        }
        else {
            // ----- Customer -----
            // Sign-up lives on the login screen here, because start_screen()
            // is in customer.cpp and is read-only for this change.
            cout << "\n=== Customer Login ===\n";
            int action = read_int("1. Log in\n2. Sign up\nChoose an option: ", 1, 2);

            if (action == 2) {
                sign_up_console(allusers, user_count);
            }

            int customer_index = -1;
            for (int attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS && customer_index == -1; attempt++) {
                customer_index = login_console(allusers, user_count, false);
                if (customer_index == -1 && attempt < MAX_LOGIN_ATTEMPTS) {
                    cout << "Attempt " << attempt << " of " << MAX_LOGIN_ATTEMPTS << " failed.\n";
                }
            }

            if (customer_index != -1) {
                customer_dashboard(allusers[customer_index].user, movies, movie_count,
                    shows, show_count, bookings, booking_count);
            }
            else {
                cout << "\nToo many failed login attempts.\n";
            }
        }
    }

    // Persist all data before leaving.
    save_users(allusers, user_count);
    save_movies(movies, movie_count);
    save_shows(shows, show_count);
    save_bookings(bookings, booking_count);

    return 0;
}
