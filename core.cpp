// Phase 0: shared helpers used by both teams.
// Dummy bodies: they compile and return a placeholder. Replace each TODO.
#include "cinema_app.h"
using namespace std;

int read_int(string prompt, int min, int max) {
	int input;
	while (true) {
		cout << prompt;
		cin >> input;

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

int find_movie(const movie movies[], int movie_count, int movie_ID) { return -1; } // TODO
int find_show(const show shows[], int show_count, int show_ID) { return -1; } // TODO
int find_booking(const booking bookings[], int booking_count, int booking_ID) { return -1; } // TODO
int find_user(const users user_list[], int user_count, string name) { return -1; } // TODO

void init_seats(show& the_show) {} // TODO
int count_free_seats(const show& the_show) { return 0; } // TODO
