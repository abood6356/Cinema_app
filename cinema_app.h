#pragma once

#include <iostream>
#include <string>

// ======================= Constants =======================
const int ROWS = 5;
const int COLS = 8;
const int MAX_MOVIES = 10;
const int MAX_SHOWS = 10;
const int MAX_BOOKINGS = 100;   // cancelled bookings keep their slot, so 10 ran out after 10 bookings in total
const int MAX_USERS = 10;
const int DISCOUNT_MIN_SEATS = 4;   // 10% off when booking this many seats or more

// ======================= Structs =======================
struct movie {
	int ID;
	std::string title;
	std::string genre;
	int duration;
	int ticket_price;
};

struct show {
	int ID;
	int movie_ID;
	int hall_number;
	int day, month, year;
	int show_time_hrs;
	int show_time_min;
	char seat_map[ROWS][COLS]; // 'O' free, 'X' booked
};

struct booking {
	int ID;
	std::string customer_name;
	int show_ID;
	bool booked_seats[ROWS][COLS]; //1 for booked, 0 for not booked
	int number_of_seats;
	int total_price;
	bool status; //1 for active, 0 for cancelled
};

struct users{
	bool user_type; //1 for admin, 0 for customer
	int ID;
	std::string user;
	std::string password;
};

// What a logic function tells its caller (console menu or GUI) happened.
enum result {
	OK,
	FULL,              // array is full / show has no free seats
	NOT_FOUND,         // movie, show, booking or user ID doesn't exist
	INVALID,           // bad value: empty text, hour 24, row 6, price <= 0 ...
	CLASH,             // hall already used at that time / name already taken
	SEAT_TAKEN,
	NOT_YOURS,         // booking belongs to another customer
	ALREADY_CANCELLED
};

// RULE: "logic" functions take parameters and return a result. No cin/cout inside them.
//       "console" functions ask the questions, call the logic, and print.
//       The Phase 2 GUI calls the same logic functions, so nothing gets rewritten.

// ================= Phase 0: shared helpers (core.cpp) =================
int read_int(std::string prompt, int min, int max);       // re-asks on letters or out of range
std::string read_line(std::string prompt);                // getline, re-asks on empty
std::string to_lower(std::string text);
std::string format_time(int hrs, int min);                // 9, 5 -> "09:05"

int find_movie(const movie movies[], int movie_count, int movie_ID);          // index or -1
int find_show(const show shows[], int show_count, int show_ID);              // index or -1
int find_booking(const booking bookings[], int booking_count, int booking_ID); // index or -1
int find_user(const users user_list[], int user_count, std::string name);   // index or -1

void init_seats(show& the_show);                          // all seats 'O'
int count_free_seats(const show& the_show);

// ================= Phase 1: Admin team (admin.cpp) =================
// A1: dashboard, add movie, list movies + shows
void admin_dashboard(movie movies[], int& movie_count, show shows[], int& show_count,
	const booking bookings[], int booking_count);
void manage_movies_menu(movie movies[], int& movie_count, show shows[], int& show_count);
void reports_menu(const movie movies[], int movie_count, const show shows[], int show_count,
	const booking bookings[], int booking_count);
result add_movie(movie movies[], int& movie_count, std::string title, std::string genre,
	int duration, int ticket_price);                                          // logic
void add_movie_console(movie movies[], int& movie_count);
void list_movies_and_shows(const movie movies[], int movie_count, const show shows[], int show_count);
void print_shows_of_movie(int movie_ID, const show shows[], int show_count); // reused by list + search

// A2: add show (movie exists, valid time, no hall clash)
bool hall_clashes(const show shows[], int show_count, const movie movies[], int movie_count,
	int hall_number, int day, int month, int year, int hrs, int min, int duration);
result add_show(show shows[], int& show_count, const movie movies[], int movie_count,
	int movie_ID, int hall_number, int day, int month, int year, int hrs, int min); // logic
void add_show_console(show shows[], int& show_count, const movie movies[], int movie_count);

// A3: occupancy and revenue reports
double occupancy_percent(const show& the_show);
int total_revenue(const booking bookings[], int booking_count);             // active bookings only
int movie_revenue(int movie_ID, const booking bookings[], int booking_count,
	const show shows[], int show_count);
void occupancy_report(const show shows[], int show_count, const movie movies[], int movie_count);
void revenue_report(const booking bookings[], int booking_count, const show shows[], int show_count,
	const movie movies[], int movie_count);

// A1 + A2 + A3: file I/O bonus (return false if the file is missing -> keep sample data)
bool load_movies(movie movies[], int& movie_count);
bool load_shows(show shows[], int& show_count);
bool load_bookings(booking bookings[], int& booking_count);
bool load_users(users user_list[], int& user_count);
void save_movies(const movie movies[], int movie_count);
void save_shows(const show shows[], int show_count);
void save_bookings(const booking bookings[], int booking_count);
void save_users(const users user_list[], int user_count);
void rebuild_seat_maps(show shows[], int show_count, const booking bookings[], int booking_count);

// ================= Phase 1: Customer + Accounts team (customer.cpp) =================
// C1: start screen, login system (main() is in cinema_app.cpp) (DONE)
int start_screen();                                       // 1 admin, 2 customer, 0 exit
int check_login(const users user_list[], int user_count, std::string name,
	std::string password, bool is_admin);                                     // logic: index or -1
result sign_up(users user_list[], int& user_count, std::string name, std::string password); // logic
int login_console(const users user_list[], int user_count, bool is_admin); // index or -1
void sign_up_console(users user_list[], int& user_count);
// Log out = choosing 0 in a dashboard, which returns to start_screen.

// C2: customer dashboard, view movies and shows, search
void customer_dashboard(std::string customer_name, const movie movies[], int movie_count,
	show shows[], int show_count, booking bookings[], int& booking_count);
bool movie_matches(const movie& the_movie, std::string query);               // title or genre, case-insensitive
void search_movie_console(const movie movies[], int movie_count, const show shows[], int show_count);

// C3: booking (seat map, seat checks, discount, ticket)
void display_seat_map(const show& the_show);
result check_seat(const show& the_show, int row, int col);                   // 0-based row/col
int calculate_price(int ticket_price, int number_of_seats);                  // applies 10% discount
result book_seats(show& the_show, const movie& the_movie, booking bookings[], int& booking_count,
	std::string customer_name, const int rows[], const int cols[], int number_of_seats); // logic
void book_seats_console(std::string customer_name, const movie movies[], int movie_count,
	show shows[], int show_count, booking bookings[], int& booking_count);
void print_ticket(const booking& the_booking, const show& the_show, const movie& the_movie);

// C4: cancelling, my bookings
result cancel_booking(booking bookings[], int booking_count, show shows[], int show_count,
	int booking_ID, std::string customer_name);                               // logic
void cancel_booking_console(std::string customer_name, booking bookings[], int booking_count,
	show shows[], int show_count);
void my_bookings(std::string customer_name, const booking bookings[], int booking_count,
	const show shows[], int show_count, const movie movies[], int movie_count);
