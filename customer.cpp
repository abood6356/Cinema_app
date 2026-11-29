// Phase 1: Customer + Accounts team (C1, C2, C3, C4).
// Dummy bodies: they compile and return a placeholder. Replace each TODO.
#include "Programming project.h"
using namespace std;

// ---------- C1: start screen, login system ----------
int start_screen() { return 0; } // TODO C1
int check_login(const users user_list[], int user_count, string name,
	string password, bool is_admin) { return -1; } // TODO C1
result sign_up(users user_list[], int& user_count, string name, string password) { return OK; } // TODO C1
int login_console(const users user_list[], int user_count, bool is_admin) { return -1; } // TODO C1
void sign_up_console(users user_list[], int& user_count) {} // TODO C1

// ---------- C2: customer dashboard, view movies and shows, search ----------
void customer_dashboard(string customer_name, const movie movies[], int movie_count,
	show shows[], int show_count, booking bookings[], int& booking_count) {} // TODO C2
bool movie_matches(const movie& the_movie, string query) { return false; } // TODO C2
void search_movie_console(const movie movies[], int movie_count, const show shows[], int show_count) {} // TODO C2

// ---------- C3: booking ----------
void display_seat_map(const show& the_show) {} // TODO C3
result check_seat(const show& the_show, int row, int col) { return OK; } // TODO C3
int calculate_price(int ticket_price, int number_of_seats) { return 0; } // TODO C3
result book_seats(show& the_show, const movie& the_movie, booking bookings[], int& booking_count,
	string customer_name, const int rows[], const int cols[], int number_of_seats) { return OK; } // TODO C3
void book_seats_console(string customer_name, const movie movies[], int movie_count,
	show shows[], int show_count, booking bookings[], int& booking_count) {} // TODO C3
void print_ticket(const booking& the_booking, const show& the_show, const movie& the_movie) {} // TODO C3

// ---------- C4: cancelling, my bookings ----------
result cancel_booking(booking bookings[], int booking_count, show shows[], int show_count,
	int booking_ID, string customer_name) { return OK; } // TODO C4
void cancel_booking_console(string customer_name, booking bookings[], int booking_count,
	show shows[], int show_count) {} // TODO C4
void my_bookings(string customer_name, const booking bookings[], int booking_count,
	const show shows[], int show_count, const movie movies[], int movie_count) {} // TODO C4
