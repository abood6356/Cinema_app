#include "cinema_app.h"
using namespace std;

int main()
{
	booking bookings[MAX_BOOKINGS];

    int booking_count = 0;

    users users[MAX_USERS] = {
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

    // Initialize all seat maps to 'O' (free)
    for (int i = 0; i < MAX_SHOWS; i++) {
        for (int j = 0; j < ROWS; j++) {
            for (int k = 0; k < COLS; k++) {
                shows[i].seat_map[j][k] = 'O';
            }
        }
    }

}
    