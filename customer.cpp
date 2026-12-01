// Phase 1: Customer + Accounts team (C1, C2, C3, C4).
// Dummy bodies: they compile and return a placeholder. Replace each TODO.
#include "cinema_app.h"
using namespace std;

// ---------- C1: start screen, login system ---------- (DONE)
int start_screen() {
	cout << "\n=== Cinema Booking System ===\n";
	cout << "1. Admin\n";
	cout << "2. Customer\n";
	cout << "0. Exit\n";
	return read_int("Choose an option: ", 0, 2);
}

int check_login(const users user_list[], int user_count, string name, string password, bool is_admin) {
	int index = find_user(user_list, user_count, name);
	if (index == -1) {
		return -1;
	}
	if (user_list[index].password == password && user_list[index].user_type == is_admin) {
		return index;
	}
	return -1;
}

result sign_up(users user_list[], int& user_count, string name, string password) {
	if (user_count >= MAX_USERS) {
		return FULL;
	}
	if (name.find_first_not_of(" \t\r\n") == string::npos || password.find_first_not_of(" \t\r\n") == string::npos) {
		return INVALID;
	}
	if (find_user(user_list, user_count, name) != -1) {
		return CLASH;
	}

	int new_id;
	if (user_count == 0) {
		new_id = 1;
	}
	else {
		new_id = user_list[user_count - 1].ID + 1;
	}
	user_list[user_count] = { false, new_id, name, password };
	user_count++;
	return OK;
}

int login_console(const users user_list[], int user_count, bool is_admin) {
	string name = read_line("Enter username: ");
	string password = read_line("Enter password: ");

	int index = check_login(user_list, user_count, name, password, is_admin);
	if (index == -1) {
		cout << "Invalid username or password.\n";
	}
	return index;
}

void sign_up_console(users user_list[], int& user_count){
	string name = read_line("Enter username: ");
	string password = read_line("Enter password: ");

	result res = sign_up(user_list, user_count, name, password);

	if (res == OK) {
		cout << "Account created successfully! You can now log in.\n";
	}
	else if (res == FULL) {
		cout << "Cannot create account: user limit reached.\n";
	}
	else if (res == CLASH) {
		cout << "Username already taken. Please try a different one.\n";
	}
	else {
		cout << "Invalid username or password.\n";
	}
}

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
