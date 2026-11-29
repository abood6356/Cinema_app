// Phase 0: shared helpers used by both teams.
// Dummy bodies: they compile and return a placeholder. Replace each TODO.
#include "Programming project.h"
using namespace std;

int read_int(string prompt, int min, int max) { return min; } // TODO
string read_line(string prompt) { return ""; } // TODO
string to_lower(string text) { return text; } // TODO
string format_time(int hrs, int min) { return "00:00"; } // TODO

int find_movie(const movie movies[], int movie_count, int movie_ID) { return -1; } // TODO
int find_show(const show shows[], int show_count, int show_ID) { return -1; } // TODO
int find_booking(const booking bookings[], int booking_count, int booking_ID) { return -1; } // TODO
int find_user(const users user_list[], int user_count, string name) { return -1; } // TODO

void init_seats(show& the_show) {} // TODO
int count_free_seats(const show& the_show) { return 0; } // TODO
