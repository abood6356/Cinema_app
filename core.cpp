// Phase 0: shared helpers used by both teams.
// done
#include "cinema_app.h"
#include <cstdlib>
using namespace std;

int read_int(string prompt, int min, int max) {
	int input;
	while (true) {
		cout << prompt;
		cin >> input;

		if (cin.eof()) {   // input closed (Ctrl+D / Ctrl+Z): stop instead of looping forever
			cout << "\nInput closed. Exiting.\n";
			exit(0);
		}
		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "Invalid input. Please enter a number.\n";
			continue;
		}

		cin.ignore(10000, '\n');

		if (input >= min && input <= max) {
			return input;
		}

		cout << "Please enter a number between " << min << " and " << max << ".\n";
	}
}

string read_line(string prompt) {
	string input;
	while (true) {
		cout << prompt;
		getline(cin, input);
		if (cin.eof() && input.empty()) {   // input closed: stop instead of looping forever
			cout << "\nInput closed. Exiting.\n";
			exit(0);
		}
		if (input.find_first_not_of(" \t\r\n") == string::npos) { //checks if input string is empty or all spaces
			cout << "Input cannot be empty" << endl;
			continue;
		}
		else
			return input;
	}
}

string to_lower(string text) {
	for (int i = 0; i < text.length(); i++) {
		if (text[i] >= 'A' && text[i] <= 'Z') {
			text[i] += 32;
		}
	}
	return text;
}

string format_time(int hrs, int min) {
	string formatted_time;
	string hours = to_string(hrs);
	string minutes = to_string(min);

	if (hrs < 10)
		hours = "0" + hours;
	if (min < 10)
		minutes = "0" + minutes;

	formatted_time = hours + ":" + minutes;
	return formatted_time;
}

int find_movie(const movie movies[], int movie_count, int movie_ID) {
	for (int i = 0; i < movie_count; i++) {
		if (movies[i].ID == movie_ID) {
			return i;
		}
	}
	return -1;
}

int find_show(const show shows[], int show_count, int show_ID) {
	for (int i = 0; i < show_count; i++) {
		if (shows[i].ID == show_ID) {
			return i;
		}
	}
	return -1;
}

int find_booking(const booking bookings[], int booking_count, int booking_ID) {
	for (int i = 0; i < booking_count; i++) {
		if (bookings[i].ID == booking_ID) {
			return i;
		}
	}
	return -1;
}

int find_user(const users user_list[], int user_count, string name) {
	for (int i = 0; i < user_count; i++) {
		if (to_lower(user_list[i].user) == to_lower(name)) {
			return i;
		}
	}
	return -1;
}

void init_seats(show& the_show){
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			the_show.seat_map[i][j] = 'O';
		}
	}
}

int count_free_seats(const show& the_show) {
	int count = 0;
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			if (the_show.seat_map[i][j] == 'O') {
				count++;
			}
		}
	}
	return count;
}
