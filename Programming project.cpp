#include "Programming project.h"
using namespace std;

int main()
{
	booking bookings[10];

    users users[10] = {
        { 1, 1, "admin", "admin123" },     // Admin account (user_type = 1)
        { 0, 2, "ahmed", "pass123" }       // Customer account (user_type = 0)
    };

    movie movies[10] = {
        { 1, "Inception", "Sci-Fi", 148, 700 },
        { 2, "The Dark Knight", "Action", 152, 500 },
        { 3, "Interstellar", "Sci-Fi", 169, 1500 }
    };

    show shows[10] = {
        { 1, 1, 1, 14, 30 }, // Show 1: Inception, Hall 1 at 14:30
        { 2, 2, 2, 17, 0 }, // Show 2: The Dark Knight, Hall 2 at 17:00
        { 3, 3, 1, 19, 45 }, // Show 3: Interstellar, Hall 1 at 19:45
        { 4, 1, 3, 22, 15 }  // Show 4: Inception, Hall 3 at 22:15
    };


}
