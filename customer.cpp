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
		save_users(user_list, user_count);   // save right after the change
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

// ---------- C2: customer dashboard, view movies and shows, search ---------- (Done)
void customer_dashboard(string customer_name, const movie movies[], int movie_count,
	show shows[], int show_count, booking bookings[], int& booking_count) {
	int choice = -1;
	while (choice != 0) {
		cout << "\n === Your Dashboard === \n";
		cout << "1- View Movies \n";
		cout << "2- Search Movies \n";
		cout << "3- Book Tickets \n";
		cout << "4- Cancel Bookings \n";
		cout << "5- View My Bookings\n";
		cout << "0- Log Out\n";
		choice = read_int("Please choose an option: ", 0, 5);
		switch (choice) {
		case 1:
			for (int i = 0; i < movie_count; i++) {
				cout << movies[i].ID << " " << movies[i].title << " (" << movies[i].genre << ") " << endl << "Duration: " << movies[i].duration << endl << "Ticket Price: " << movies[i].ticket_price << endl;
				print_shows_of_movie(movies[i].ID, shows, show_count);   // spec: view movies AND their shows
				cout << endl;
			}
			break;
		case 2:
			search_movie_console(movies, movie_count, shows, show_count);
			break;
		case 3:
			book_seats_console(customer_name, movies, movie_count,
				shows, show_count, bookings, booking_count);
			break;
		case 4:
			cancel_booking_console(customer_name, bookings, booking_count,
				shows, show_count);
			break;
		case 5:
			my_bookings(customer_name, bookings, booking_count,
				shows, show_count, movies, movie_count);
			break;
		case 0:
			cout << "Logging Out. Goodbye " << customer_name <<"!" << endl;
			break;
		}

	}
}

 

bool movie_matches(const movie& the_movie, string query) {
	if ((to_lower(the_movie.title).find(to_lower(query)) != string::npos) || (to_lower(the_movie.genre).find(to_lower(query)) != string::npos))
		return true;
	else
		return false;
	}


void search_movie_console(const movie movies[], int movie_count, const show shows[], int show_count) {
	string query = read_line("Please enter the movie you want to search for: ");
	bool found = false;
	
	for (int i = 0; i < movie_count; i++) {
		if (movie_matches(movies[i], query)){
			cout << endl << movies[i].title << "  (" << movies[i].genre << ") " <<endl;
			found = true;
			bool shows_found = false;
			cout << "Available Shows: " << endl;
			for (int j = 0; j < show_count; j++) {
				if (movies[i].ID == shows[j].movie_ID) {
					shows_found = true;
					cout << "Show ID: " << shows[j].ID << endl << "Date: " << shows[j].day << "/" << shows[j].month << "/" << shows[j].year << endl;
					cout << "Time: " << format_time(shows[j].show_time_hrs, shows[j].show_time_min) << endl << "Hall: " << shows[j].hall_number << endl << "Available seats: " << count_free_seats(shows[j]);
					cout << endl << endl;
				}
			}
			if (shows_found == false)
				cout << "There are no available show times for this movie\n";
		}
	}
	if (found == false)
		cout << "Movie not found\n";
}



// ---------- C3: booking ----------
void display_seat_map(const show& the_show) {
	cout << "\n      SCREEN\n    ";
	for (int c = 0; c < COLS; c++) cout << c + 1 << " ";
	cout << "\n";
	for (int r = 0; r < ROWS; r++) {
		cout << "R" << r + 1 << "  ";
		for (int c = 0; c < COLS; c++) cout << the_show.seat_map[r][c] << " ";
		cout << "\n";
	}
	cout << "(O = free, X = booked)\n";
}

result check_seat(const show& the_show, int row, int col) {
	if (row < 0 || row >= ROWS || col < 0 || col >= COLS) { return INVALID; }
	if (the_show.seat_map[row][col] == 'X') { return SEAT_TAKEN; }
	return OK;
}

int calculate_price(int ticket_price, int number_of_seats) {
	int total_price = ticket_price * number_of_seats;
	if (number_of_seats >= DISCOUNT_MIN_SEATS) { total_price -= total_price / 10; } // integer 10% off, no double rounding
	return total_price;
}

result book_seats(show& the_show, const movie& the_movie, booking bookings[], int& booking_count,
	string customer_name, const int rows[], const int cols[], int number_of_seats) {
	if (booking_count >= MAX_BOOKINGS) { return FULL; }
	if (number_of_seats < 1 || number_of_seats > ROWS * COLS) { return INVALID; }

	// check every seat first so a bad one books nothing
	for (int i = 0; i < number_of_seats; i++) {
		result r = check_seat(the_show, rows[i], cols[i]);
		if (r != OK) { return r; }
		for (int j = 0; j < i; j++) {                    // same seat listed twice
			if (rows[j] == rows[i] && cols[j] == cols[i]) { return SEAT_TAKEN; }
		}
	}

	booking& b = bookings[booking_count];
	b.ID = (booking_count == 0) ? 1 : bookings[booking_count - 1].ID + 1;
	b.customer_name = customer_name;
	b.show_ID = the_show.ID;
	for (int r = 0; r < ROWS; r++) {
		for (int c = 0; c < COLS; c++) { b.booked_seats[r][c] = false; }
	}
	for (int i = 0; i < number_of_seats; i++) {
		the_show.seat_map[rows[i]][cols[i]] = 'X';
		b.booked_seats[rows[i]][cols[i]] = true;
	}
	b.number_of_seats = number_of_seats;
	b.total_price = calculate_price(the_movie.ticket_price, number_of_seats);
	b.status = true;
	booking_count++;
	return OK;
}

void print_ticket(const booking& the_booking, const show& the_show, const movie& the_movie) {
	cout << "\n========== TICKET ==========\n";
	cout << "Booking #" << the_booking.ID << "\n";
	cout << "Customer : " << the_booking.customer_name << "\n";
	cout << "Movie    : " << the_movie.title << " (" << the_movie.genre << ")\n";
	cout << "Date     : " << the_show.day << "/" << the_show.month << "/" << the_show.year << "\n";
	cout << "Time     : " << format_time(the_show.show_time_hrs, the_show.show_time_min) << "\n";
	cout << "Hall     : " << the_show.hall_number << "\n";
	cout << "Seats    : ";
	for (int r = 0; r < ROWS; r++) {
		for (int c = 0; c < COLS; c++) {
			if (the_booking.booked_seats[r][c]) { cout << "(R" << r + 1 << ",C" << c + 1 << ") "; }
		}
	}
	cout << "\n";
	if (the_booking.number_of_seats >= DISCOUNT_MIN_SEATS) { cout << "Discount : 10% applied\n"; }
	cout << "Total    : " << the_booking.total_price << "\n";
	cout << "============================\n";
}

void book_seats_console(string customer_name, const movie movies[], int movie_count,
	show shows[], int show_count, booking bookings[], int& booking_count) {
	cout << "\n=== Book Tickets ===\n";
	if (show_count == 0) { cout << "There are no shows to book.\n"; return; }
	for (int i = 0; i < show_count; i++) {
		int m = find_movie(movies, movie_count, shows[i].movie_ID);
		cout << "Show " << shows[i].ID << ": " << (m == -1 ? "Unknown" : movies[m].title)
			<< " | " << shows[i].day << "/" << shows[i].month << "/" << shows[i].year
			<< " " << format_time(shows[i].show_time_hrs, shows[i].show_time_min)
			<< " | Hall " << shows[i].hall_number
			<< " | Free: " << count_free_seats(shows[i]) << "\n";
	}

	int show_ID = read_int("Show ID (0 to go back): ", 0, 9999);
	if (show_ID == 0) { return; }
	int s = find_show(shows, show_count, show_ID);
	if (s == -1) { cout << "No show with that ID.\n"; return; }
	int m = find_movie(movies, movie_count, shows[s].movie_ID);
	if (m == -1) { cout << "That show's movie no longer exists.\n"; return; }
	int free_seats = count_free_seats(shows[s]);
	if (free_seats == 0) { cout << "This show is sold out.\n"; return; }
	if (booking_count >= MAX_BOOKINGS) { cout << "Booking limit reached.\n"; return; }

	display_seat_map(shows[s]);
	int n = read_int("How many seats? ", 1, free_seats);
	if (n >= DISCOUNT_MIN_SEATS) { cout << "10% discount applies!\n"; }

	int rows[ROWS * COLS], cols[ROWS * COLS];
	for (int i = 0; i < n; i++) {
		while (true) {
			cout << "Seat " << i + 1 << " of " << n << ":\n";
			int r = read_int("  Row: ", 1, ROWS) - 1;
			int c = read_int("  Column: ", 1, COLS) - 1;
			bool repeated = false;
			for (int j = 0; j < i; j++) { if (rows[j] == r && cols[j] == c) { repeated = true; } }
			if (repeated) { cout << "  You already picked that seat.\n"; continue; }
			if (check_seat(shows[s], r, c) == SEAT_TAKEN) { cout << "  That seat is taken. Pick another.\n"; continue; }
			rows[i] = r; cols[i] = c;
			break;
		}
	}

	result res = book_seats(shows[s], movies[m], bookings, booking_count, customer_name, rows, cols, n);
	if (res == OK) {
		print_ticket(bookings[booking_count - 1], shows[s], movies[m]);
		save_bookings(bookings, booking_count);   // save right after the change (seat maps are rebuilt from bookings on load)
	}
	else if (res == FULL) { cout << "Booking limit reached.\n"; }
	else if (res == SEAT_TAKEN) { cout << "One of those seats was just taken. Nothing was booked.\n"; }
	else { cout << "Could not book the seats.\n"; }
}

// ---------- C4: cancelling, my bookings ----------
result cancel_booking(booking bookings[], int booking_count, show shows[], int show_count,
	int booking_ID, string customer_name) {
	// find the booking
	int b = find_booking(bookings, booking_count, booking_ID);
	if (b == -1) {
		return NOT_FOUND;
	}

	// it must be this customer's booking
	if (bookings[b].customer_name != customer_name) {
		return NOT_YOURS;
	}

	// can't cancel it twice
	if (bookings[b].status == false) {
		return ALREADY_CANCELLED;
	}

	// find the show of this booking
	int s = find_show(shows, show_count, bookings[b].show_ID);
	if (s == -1) {
		return NOT_FOUND;
	}

	// make the seats free again
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			if (bookings[b].booked_seats[i][j] == true) {
				shows[s].seat_map[i][j] = 'O';
			}
		}
	}
	bookings[b].status = false;
	return OK;
}

void cancel_booking_console(string customer_name, booking bookings[], int booking_count,
	show shows[], int show_count) {
	cout << "\n=== Cancel a Booking ===\n";

	                                        // show the active bookings of this customer
	bool found = false;
	for (int i = 0; i < booking_count; i++) {
		if (bookings[i].customer_name == customer_name && bookings[i].status == true) {
			if (found == false) {
				cout << "Your active bookings:\n";
				found = true;
			}
			cout << "Booking #" << bookings[i].ID << " | Show #" << bookings[i].show_ID
				<< " | Total: " << bookings[i].total_price << "\n";
		}
	}
	if (found == false) {
		cout << "You have no active bookings to cancel.\n";
		return;
	}

	int id = read_int("Booking ID to cancel (0 to go back): ", 0, 9999);
	if (id == 0) {
		return;
	}

	result res = cancel_booking(bookings, booking_count, shows, show_count, id, customer_name);
	if (res == OK) {
		int b = find_booking(bookings, booking_count, id);
		cout << "Booking #" << id << " cancelled. Its seats are free again.\n";
		cout << "Refund: " << bookings[b].total_price << "\n";
		save_bookings(bookings, booking_count);   // save right after the change
	}
	else if (res == NOT_FOUND) {
		cout << "No booking found for that ID.\n";
	}
	else if (res == NOT_YOURS) {
		cout << "That booking belongs to another customer.\n";
	}
	else if (res == ALREADY_CANCELLED) {
		cout << "That booking is already cancelled.\n";
	}
	else {
		cout << "Could not cancel the booking.\n";
	}
}

void my_bookings(string customer_name, const booking bookings[], int booking_count,
	const show shows[], int show_count, const movie movies[], int movie_count) {
	cout << "\n=== My Bookings ===\n";
	bool found = false;

	for (int i = 0; i < booking_count; i++) {
		// skip bookings of other customers
		if (bookings[i].customer_name != customer_name) {
			continue;
		}
		found = true;
		cout << "\nBooking #" << bookings[i].ID << "\n";

		// get the show and the movie
		int s = find_show(shows, show_count, bookings[i].show_ID);
		if (s == -1) {
			cout << "Show not found\n";
		}
		else {
			int m = find_movie(movies, movie_count, shows[s].movie_ID);
			if (m == -1) {
				cout << "Movie : Unknown\n";
			}
			else {
				cout << "Movie : " << movies[m].title << "\n";
			}
			cout << "Date  : " << shows[s].day << "/" << shows[s].month << "/" << shows[s].year << "\n";
			cout << "Time  : " << format_time(shows[s].show_time_hrs, shows[s].show_time_min) << "\n";
		}
		// print the seats
		cout << "Seats : ";
		for (int r = 0; r < ROWS; r++) {
			for (int c = 0; c < COLS; c++) {
				if (bookings[i].booked_seats[r][c] == true) {
					cout << "(R" << r + 1 << ",C" << c + 1 << ") ";
				}
			}
		}
		cout << "\n";
		cout << "Total : " << bookings[i].total_price << "\n";

		if (bookings[i].status == true) {
			cout << "Status: Active\n";
		}
		else {
			cout << "Status: Cancelled\n";
		}
	}

	if (found == false) {
		cout << "No bookings.\n";
	}
}

