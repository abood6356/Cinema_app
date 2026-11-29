// Phase 1: Admin team (A1, A2, A3).
// Dummy bodies: they compile and return a placeholder. Replace each TODO.
#include "Programming project.h"
using namespace std;

// ---------- A1: dashboard, add movie, list movies + shows ----------
void admin_dashboard(movie movies[], int& movie_count, show shows[], int& show_count,
	const booking bookings[], int booking_count) {} // TODO A1
void manage_movies_menu(movie movies[], int& movie_count, show shows[], int& show_count) {} // TODO A1
void reports_menu(const movie movies[], int movie_count, const show shows[], int show_count,
	const booking bookings[], int booking_count) {} // TODO A1
result add_movie(movie movies[], int& movie_count, string title, string genre,
	int duration, int ticket_price) { return OK; } // TODO A1
void add_movie_console(movie movies[], int& movie_count) {} // TODO A1
void list_movies_and_shows(const movie movies[], int movie_count, const show shows[], int show_count) {} // TODO A1
void print_shows_of_movie(int movie_ID, const show shows[], int show_count) {} // TODO A1

// ---------- A2: add show ----------
bool hall_clashes(const show shows[], int show_count, const movie movies[], int movie_count,
	int hall_number, int day, int month, int year, int hrs, int min, int duration) {
	return false;} // TODO A2
result add_show(show shows[], int& show_count, const movie movies[], int movie_count,
	int movie_ID, int hall_number, int day, int month, int year, int hrs, int min) {
	return OK;} // TODO A2
void add_show_console(show shows[], int& show_count, const movie movies[], int movie_count) {} // TODO A2

// ---------- A3: occupancy and revenue reports ----------
double occupancy_percent(const show& the_show) { return 0.0; } // TODO A3
int total_revenue(const booking bookings[], int booking_count) { return 0; } // TODO A3
int movie_revenue(int movie_ID, const booking bookings[], int booking_count,
	const show shows[], int show_count) { return 0; } // TODO A3
void occupancy_report(const show shows[], int show_count, const movie movies[], int movie_count) {} // TODO A3
void revenue_report(const booking bookings[], int booking_count, const show shows[], int show_count,
	const movie movies[], int movie_count) {} // TODO A3

// ---------- A1 + A2 + A3: file I/O ----------
bool load_movies(movie movies[], int& movie_count) { return false; } // TODO
bool load_shows(show shows[], int& show_count) { return false; } // TODO
bool load_bookings(booking bookings[], int& booking_count) { return false; } // TODO
bool load_users(users user_list[], int& user_count) { return false; } // TODO
void save_movies(const movie movies[], int movie_count) {} // TODO
void save_shows(const show shows[], int show_count) {} // TODO
void save_bookings(const booking bookings[], int booking_count) {} // TODO
void save_users(const users user_list[], int user_count) {} // TODO
void rebuild_seat_maps(show shows[], int show_count, const booking bookings[], int booking_count) {} // TODO
