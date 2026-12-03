#pragma once //so headers don't get pasted twice

#include <iostream>
#include <string>

// ======================= Constants =======================
const int ROWS = 5;
const int COLS = 8;
const int MAX_MOVIES = 10;
const int MAX_SHOWS = 10;
const int MAX_BOOKINGS = 10;
const int MAX_USERS = 10;
const int DISCOUNT_MIN_SEATS = 4;   // 10% off when booking this many seats or more

// ======================= Structs =======================
struct movie {
	int ID;
	std::string title;
	std::string genre; 
	int duration; //in minutes
	int ticket_price; //price of one seat
}; 

struct show {
	int ID;
	int movie_ID; //which movie is playing - connected to movie.ID
	int hall_number;
	int day, month, year;
	int show_time_hrs;
	int show_time_min;
	char seat_map[ROWS][COLS]; // 'O' free, 'X' booked
};

struct booking {
	int ID;
	std::string customer_name;
	int show_ID; //connected to show.ID 
	bool booked_seats[ROWS][COLS]; //1 for booked, 0 for not booked - separate for each showing
	int number_of_seats;
	int total_price;
	bool status; //1 for active, 0 for cancelled
};

struct users{
	bool user_type; //1 for admin, 0 for customer
	int ID;
	std::string user; //()name
	std::string password;
};

// What a logic function tells its caller (console menu or GUI) happened.
enum result {
	OK,
	FULL,              // array is full / show has no free seats
	NOT_FOUND,         // movie, show, booking or user ID doesn't exist
	INVALID,           // bad value: empty text, hour 24, row 6, price <= 0, etc...
	CLASH,             // hall already used at that time / name already taken
	SEAT_TAKEN,		   // that seat is 'X'
	NOT_YOURS,         // booking belongs to another customer
	ALREADY_CANCELLED
};

// RULE: "logic" functions take parameters and return a result or number. No cin/cout inside them.
//       "console" ending in _console: functions ask the questions, call the logic and prints.
//       The Phase 2 GUI calls the same logic functions so that nothing gets rewritten.

// ================= Phase 0: shared helpers (core.cpp) =================
int read_int(std::string prompt, int min, int max);       // prints the prompt and reads a number + asks again on letters or out of range values
std::string read_line(std::string prompt);                // getline (reads a full line with spaces) + asks again if it's empty
std::string to_lower(std::string text);
std::string format_time(int hrs, int min);                // 9, 5 -> "09:05" - clock time

int find_movie(const movie movies[], int movie_count, int movie_ID);          // returns index or -1
int find_show(const show shows[], int show_count, int show_ID);              // returns index or -1
int find_booking(const booking bookings[], int booking_count, int booking_ID); // returns index or -1
int find_user(const users user_list[], int user_count, std::string name);   // returns index or -1 and ignores captial letters

void init_seats(show& the_show);                          // all seats 'O'
int count_free_seats(const show& the_show);

// ================= Phase 1: Admin team (admin.cpp) =================
// A1: dashboard, add movie, list movies + shows
void admin_dashboard(movie movies[], int& movie_count, show shows[], int& show_count,
	const booking bookings[], int booking_count); // manages movies, add show, reports with '0' = log out
void manage_movies_menu(movie movies[], int& movie_count, show shows[], int& show_count); // sub-menu: adds a movie + lists movies
void reports_menu(const movie movies[], int movie_count, const show shows[], int show_count,
	const booking bookings[], int booking_count); // sub-menu: occupancy + revenue report
result add_movie(movie movies[], int& movie_count, std::string title, std::string genre,
	int duration, int ticket_price); // logic function - checks the values (title not empty, price > 0, array not full) + gives the movie the next ID and adds it
void add_movie_console(movie movies[], int& movie_count); // asks for the title, genre, duration and price and then calls `add_movie` 
void list_movies_and_shows(const movie movies[], int movie_count, const show shows[], int show_count); // prints each movie and its shows
void print_shows_of_movie(int movie_ID, const show shows[], int show_count); // reused by movie list + C2 search - prints all shows of a single movie

// A2: add show (movie exists, valid time, no hall clash)
bool hall_clashes(const show shows[], int show_count, const movie movies[], int movie_count,
	int hall_number, int day, int month, int year, int hrs, int min, int duration); // `true` if overlap date AND time - uses movie.duration
result add_show(show shows[], int& show_count, const movie movies[], int movie_count,
	int movie_ID, int hall_number, int day, int month, int year, int hrs, int min); // logic function - checks if movie exists, time valid, hall free and gives the show the next ID and calls `init_seats` and adds it
void add_show_console(show shows[], int& show_count, const movie movies[], int movie_count); // calls add_show - asks user the questions

// A3: occupancy and revenue reports
double occupancy_percent(const show& the_show); // (taken seats / 40) * 100
int total_revenue(const booking bookings[], int booking_count); // sum of `total_price` over active bookings 
int movie_revenue(int movie_ID, const booking bookings[], int booking_count,
	const show shows[], int show_count); // same sum of `total_revnue()` but only for bookings whose show plays that movie
void occupancy_report(const show shows[], int show_count, const movie movies[], int movie_count); // prints every show with its % full
void revenue_report(const booking bookings[], int booking_count, const show shows[], int show_count,
	const movie movies[], int movie_count); // prints the revenue of each movie and the full total

// A1 + A2 + A3: file I/O bonus (return false if the file is missing -> keep sample data)
bool load_movies(movie movies[], int& movie_count); // reads arrays from the text files, returns false if missing and reuses the sample data in `main`
bool load_shows(show shows[], int& show_count);  // ^^^
bool load_bookings(booking bookings[], int& booking_count); // ^^^
bool load_users(users user_list[], int& user_count); // ^^^
void save_movies(const movie movies[], int movie_count); // writes the arrarys to files
void save_shows(const show shows[], int show_count); // ^^^
void save_bookings(const booking bookings[], int booking_count); // ^^^
void save_users(const users user_list[], int user_count); // ^^^
void rebuild_seat_maps(show shows[], int show_count, const booking bookings[], int booking_count); // after loading, rebuilds each show's `seat_map` from the active bookings' `booked_seats` 

// ================= Phase 1: Customer + Accounts team (customer.cpp) =================
// C1: start screen, login system (main() is in cinema_app.cpp) (DONE)
int start_screen();                                       // prints 1 admin, 2 customer, 0 exit and returns choice
int check_login(const users user_list[], int user_count, std::string name,
	std::string password, bool is_admin); // logic function - returns index if name, password and type match otherwise -1
result sign_up(users user_list[], int& user_count, std::string name, std::string password); // logic function - adds a new customer oor returns: `FULL`, `INVALID` (if empty), `CLASH` (name already taken) otherwise `OK`
int login_console(const users user_list[], int user_count, bool is_admin); // Asks for username, password and calls `check_login()` returns index or -1
void sign_up_console(users user_list[], int& user_count); // Asks and calls `sign_up()` and prints the outcome
// Log out = choosing 0 in a dashboard, which returns to `start_screen()`.

// C2: customer dashboard, view movies and shows, search
void customer_dashboard(std::string customer_name, const movie movies[], int movie_count,
	show shows[], int show_count, booking bookings[], int& booking_count); // view movies, search, book, cancel, my bookings, 0 = logout
bool movie_matches(const movie& the_movie, std::string query); // title or genre, case-insensitive uses `to_lower()` and `find()`
void search_movie_console(const movie movies[], int movie_count, const show shows[], int show_count); // asks for a search word and prints movies that match with `print_shows_of_movie()`

// C3: booking (seat map, seat checks, discount, ticket)
void display_seat_map(const show& the_show); // Draws 5x8 grid of 0/X
result check_seat(const show& the_show, int row, int col); // 0-based row/col - `INVALID`, `SEAT_TAKEN`, `OK`
int calculate_price(int ticket_price, int number_of_seats); // price * seats and applies 10% discount at `DISCOUNT_MIN_SEATS` or more
result book_seats(show& the_show, const movie& the_movie, booking bookings[], int& booking_count,
	std::string customer_name, const int rows[], const int cols[], int number_of_seats); // logic function - checks all the seats, marks them 'X' and creates the booking
void book_seats_console(std::string customer_name, const movie movies[], int movie_count,
	show shows[], int show_count, booking bookings[], int& booking_count); // Asks for the show, the seats, calls `book_seats()` and prints the ticket
void print_ticket(const booking& the_booking, const show& the_show, const movie& the_movie); // prints the receipt

// C4: cancelling, my bookings
result cancel_booking(booking bookings[], int booking_count, show shows[], int show_count,
	int booking_ID, std::string customer_name); // logic function - looks up the booking `find_booking()`, checks if it is for the correct customer and then either frees it or not and changes `status`
void cancel_booking_console(std::string customer_name, booking bookings[], int booking_count,
	show shows[], int show_count); // Asks for a booking ID and calls `cancel_booking()` and prints the outcome
void my_bookings(std::string customer_name, const booking bookings[], int booking_count,
	const show shows[], int show_count, const movie movies[], int movie_count); // Lists the customer's bookings: movie, date, seats, price, active/cancelled
