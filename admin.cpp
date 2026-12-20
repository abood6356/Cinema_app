// Phase 1: Admin team (A1, A2, A3).
// Dummy bodies: they compile and return a placeholder. Replace each TODO.
#include "cinema_app.h"
#include <iomanip>
#include <fstream>
using namespace std;

// ---------- A1 + A2: dashboard, movies, shows ----------
static bool blank(const string& s) { return s.find_first_not_of(" \t\r\n") == string::npos; }

// ---------- A1 ----------
result add_movie(movie movies[], int& movie_count, string title, string genre,
	int duration, int ticket_price) {
	if (movie_count >= MAX_MOVIES) return FULL;
	if (blank(title) || blank(genre) || duration <= 0 || ticket_price <= 0) return INVALID;
	int id = (movie_count == 0) ? 1 : movies[movie_count - 1].ID + 1;
	movies[movie_count] = { id, title, genre, duration, ticket_price };
	movie_count++;
	return OK;
}

void add_movie_console(movie movies[], int& movie_count) {
	cout << "\n=== Add a Movie ===\n";
	string title = read_line("Title: ");
	string genre = read_line("Genre: ");
	int duration = read_int("Duration (minutes): ", 1, 600);
	int price = read_int("Ticket price: ", 1, 100000);
	result res = add_movie(movies, movie_count, title, genre, duration, price);
	if (res == OK) cout << "Movie added with ID " << movies[movie_count - 1].ID << ".\n";
	else if (res == FULL) cout << "Cannot add: movie limit reached.\n";
	else cout << "Invalid movie details.\n";
}

void print_shows_of_movie(int movie_ID, const show shows[], int show_count) {
	bool any = false;
	for (int i = 0; i < show_count; i++) {
		if (shows[i].movie_ID != movie_ID) continue;
		any = true;
		cout << "   Show " << shows[i].ID << " | " << shows[i].day << "/" << shows[i].month << "/" << shows[i].year
			<< " " << format_time(shows[i].show_time_hrs, shows[i].show_time_min)
			<< " | Hall " << shows[i].hall_number
			<< " | Free seats: " << count_free_seats(shows[i]) << "\n";
	}
	if (!any) cout << "   No shows.\n";
}

void list_movies_and_shows(const movie movies[], int movie_count, const show shows[], int show_count) {
	cout << "\n=== Movies and Shows ===\n";
	if (movie_count == 0) { cout << "No movies yet.\n"; return; }
	for (int i = 0; i < movie_count; i++) {
		cout << movies[i].ID << ". " << movies[i].title << " (" << movies[i].genre << ") "
			<< movies[i].duration << " min, price " << movies[i].ticket_price << "\n";
		print_shows_of_movie(movies[i].ID, shows, show_count);
	}
}

// ---------- A2 ----------
bool hall_clashes(const show shows[], int show_count, const movie movies[], int movie_count,
	int hall_number, int day, int month, int year, int hrs, int min, int duration) {
	int start = hrs * 60 + min, end = start + duration;
	for (int i = 0; i < show_count; i++) {
		if (shows[i].hall_number != hall_number || shows[i].day != day
			|| shows[i].month != month || shows[i].year != year) continue;
		int m = find_movie(movies, movie_count, shows[i].movie_ID);
		int old_start = shows[i].show_time_hrs * 60 + shows[i].show_time_min;
		int old_end = old_start + (m == -1 ? 0 : movies[m].duration);
		if (start < old_end && old_start < end) return true; // time ranges overlap
	}
	return false;
}

result add_show(show shows[], int& show_count, const movie movies[], int movie_count,
	int movie_ID, int hall_number, int day, int month, int year, int hrs, int min) {
	int m = find_movie(movies, movie_count, movie_ID);
	if (m == -1) return NOT_FOUND;
	if (show_count >= MAX_SHOWS) return FULL;
	if (hrs < 0 || hrs > 23 || min < 0 || min > 59 || hall_number < 1
		|| day < 1 || day > 31 || month < 1 || month > 12 || year < 2000) return INVALID;
	if (hall_clashes(shows, show_count, movies, movie_count, hall_number, day, month, year,
		hrs, min, movies[m].duration)) return CLASH;
	show& s = shows[show_count];
	s.ID = (show_count == 0) ? 1 : shows[show_count - 1].ID + 1;
	s.movie_ID = movie_ID; s.hall_number = hall_number;
	s.day = day; s.month = month; s.year = year;
	s.show_time_hrs = hrs; s.show_time_min = min;
	init_seats(s);
	show_count++;
	return OK;
}

void add_show_console(show shows[], int& show_count, const movie movies[], int movie_count) {
	cout << "\n=== Add a Show ===\n";
	if (movie_count == 0) { cout << "Add a movie first.\n"; return; }
	for (int i = 0; i < movie_count; i++)
		cout << movies[i].ID << ". " << movies[i].title << " (" << movies[i].duration << " min)\n";
	int movie_ID = read_int("Movie ID: ", 1, 9999);
	int hall = read_int("Hall number: ", 1, 99);
	int day = read_int("Day: ", 1, 31);
	int month = read_int("Month: ", 1, 12);
	int year = read_int("Year: ", 2000, 2100);
	int hrs = read_int("Hour (0-23): ", 0, 23);
	int min = read_int("Minute (0-59): ", 0, 59);
	result res = add_show(shows, show_count, movies, movie_count, movie_ID, hall, day, month, year, hrs, min);
	if (res == OK) cout << "Show added with ID " << shows[show_count - 1].ID << ".\n";
	else if (res == NOT_FOUND) cout << "No movie with that ID.\n";
	else if (res == FULL) cout << "Cannot add: show limit reached.\n";
	else if (res == CLASH) cout << "That hall is already in use at that time.\n";
	else cout << "Invalid date or time.\n";
}

// ---------- menus ----------
void manage_movies_menu(movie movies[], int& movie_count, show shows[], int& show_count) {
	int choice = -1;
	while (choice != 0) {
		cout << "\n=== Manage Movies and Shows ===\n"
			<< "1. Add a movie\n2. Add a show\n3. View all movies and shows\n0. Back\n";
		choice = read_int("Choose an option: ", 0, 3);
		if (choice == 1) add_movie_console(movies, movie_count);
		else if (choice == 2) add_show_console(shows, show_count, movies, movie_count);
		else if (choice == 3) list_movies_and_shows(movies, movie_count, shows, show_count);
	}
}

void reports_menu(const movie movies[], int movie_count, const show shows[], int show_count,
	const booking bookings[], int booking_count) {
	int choice = -1;
	while (choice != 0) {
		cout << "\n=== Reports ===\n1. Occupancy report\n2. Revenue report\n0. Back\n";
		choice = read_int("Choose an option: ", 0, 2);
		if (choice == 1) occupancy_report(shows, show_count, movies, movie_count);
		else if (choice == 2) revenue_report(bookings, booking_count, shows, show_count, movies, movie_count);
	}
}

void admin_dashboard(movie movies[], int& movie_count, show shows[], int& show_count,
	const booking bookings[], int booking_count) {
	int choice = -1;
	while (choice != 0) {
		cout << "\n=== Admin Dashboard ===\n1. Manage movies and shows\n2. View reports\n0. Log out\n";
		choice = read_int("Choose an option: ", 0, 2);
		if (choice == 1) manage_movies_menu(movies, movie_count, shows, show_count);
		else if (choice == 2) reports_menu(movies, movie_count, shows, show_count, bookings, booking_count);
	}
	cout << "Logged out.\n";
}

// ---------- A3: occupancy and revenue reports ----------
//function              //calculates the percentage of occupied seats for all 40.
double occupancy_percent(const show& the_show)
{
	int booked = 0;
	double occupancy;
	for (int i = 0; i < ROWS;i++)
	{
		for (int j = 0;j < COLS;j++)
		{
			if (the_show.seat_map[i][j] == 'X')
				booked++;

		}
	}
	occupancy = (booked * 100.0) / (ROWS * COLS);
	return occupancy;
}
//Calculates the total revenue of the whole day for all booked seats.
int total_revenue(const booking bookings[], int booking_count)
{
	int totalrev = 0;
	for (int i = 0; i < booking_count; i++)
	{
		if (bookings[i].status == true)
			totalrev += bookings[i].total_price;
	}
	return totalrev;
}

int movie_revenue(int movie_ID, const booking bookings[], int booking_count,
	const show shows[], int show_count) //el arba7 beta3et kol film/movie
{
	int Trevenue = 0;
	for (int i = 0;i < booking_count;i++)
	{
		if (bookings[i].status == true )
		{

			for (int j = 0; j < show_count;j++)
			{          // ehna benet2aked en nafs el movie ely eta5ed meno place howa howa nafs el movie ely ethagaz meno fe el show beta3o
					   //wala la w ben3ed ba2a law homa fe3lan nafs el movie w el show 3adad el costumers ely hagazo
				if (movie_ID == shows[j].movie_ID &&
					bookings[i].show_ID == shows[j].ID)
				{
					Trevenue += bookings[i].total_price;  //3ayzeen ne3raf whether 3ayzeen ncount el bookings w el shows wala la 

				}
			}
		}
	}
	return Trevenue;
}

void occupancy_report(const show shows[], int show_count, const movie movies[], int movie_count) // benetba3 3adad el costumers ely hagazo fe report
{
	for (int i = 0;i < show_count;i++)
	{
		for (int j = 0; j < movie_count;j++)
		{
			if (shows[i].movie_ID == movies[j].ID)
			{
				cout << "MOVIE NAME :" << endl << movies[j].title << endl;
				cout << "DATE :" << endl << shows[i].day << "/" << shows[i].month << "/" << shows[i].year << endl;
				cout << "TIME :" << format_time(shows[i].show_time_hrs, shows[i].show_time_min) << endl;
				cout << "HALL :" <<endl<< shows[i].hall_number << endl;
				cout << "THE OCCUPANCY :" <<endl<< fixed << setprecision(1) << occupancy_percent(shows[i]) << "%"<< endl;
				cout << "THE SHOW ID IS :" <<endl<< shows[i].ID << endl;
				cout << "****************************************************************" << endl;
			}
		}
	}

}
void revenue_report(const booking bookings[], int booking_count, const show shows[], int show_count,
	const movie movies[], int movie_count) // benetba3 report fe total price of the whole cinema'
{
	cout << "CINEMA REVENUE REPORT :" << endl;
	cout << "TOTAL REVENUE :" << endl;
	cout << total_revenue(bookings, booking_count) << " LE" << endl;
	cout << "REVENUE FOR EACH MOVIE :" << endl;
	for (int i = 0;i < movie_count; i++)
	{
		cout << "MOVIE NAME :" << movies[i].title << endl;
		cout << movie_revenue(movies[i].ID, bookings, booking_count,
			shows, show_count) << " LE" << endl;

	}

}

// ---------- A1 + A2 + A3: file I/O ----------
void save_movies(const movie movies[], int movie_count)
{

    ofstream file("movies.txt");
    if (!file.is_open())
    {
        cout << "Error opening this file" << endl;
        return;
    }
    file << movie_count << endl;
    for (int i = 0; i < movie_count;i++)
    {
        file << movies[i].ID << endl
            << movies[i].genre << endl
            << movies[i].title << endl
            << movies[i].ticket_price << endl
            << movies[i].duration << endl;
    }
    file.close();
}
//read
bool load_movies(movie movies[], int& movie_count)
{
    ifstream file("movies.txt");
    if (!file.is_open())
    {
        return false;
    }
    file >> movie_count;
    if (file.fail() || movie_count<0 || movie_count> MAX_MOVIES)
    {
        movie_count = 0;
        return false;
    }
    for (int i = 0; i < movie_count;i++)
    {
        file >> movies[i].ID;
        getline(file >> ws, movies[i].genre);
        getline(file >> ws, movies[i].title);
        file >> movies[i].ticket_price;
        file >> movies[i].duration;
        if (file.fail())
        {
            movie_count = 0;
            return false;
        }

    }
    file.close();
    return true;
}

void save_shows(const show shows[], int show_count)
{
    ofstream file("shows.txt");
    if (!file.is_open())
    {
        cout << "Error opening this file" << endl;
        return;
    }
    file << show_count << endl;
    for (int d = 0; d < show_count;d++)
    {
        file << shows[d].ID << endl
            << shows[d].movie_ID << endl
            << shows[d].hall_number << endl
            << shows[d].day << endl
            << shows[d].month << endl
            << shows[d].year << endl
            << shows[d].show_time_hrs << endl
            << shows[d].show_time_min << endl;
    }
    file.close();
}

bool load_shows(show shows[], int& show_count)
{
    ifstream file("shows.txt");
    if (!file.is_open())
    {
        return false;
    }
    file >> show_count;
    if (file.fail() || show_count<0 || show_count> MAX_SHOWS)
    {
        show_count = 0;
        return false;
    }
    for (int i = 0; i < show_count;i++)
    {
        file >> shows[i].ID
            >> shows[i].movie_ID
            >> shows[i].hall_number
            >> shows[i].day
            >> shows[i].month
            >> shows[i].year
            >> shows[i].show_time_hrs
            >> shows[i].show_time_min;

        if (file.fail())
        {
            show_count = 0;
            return false;
        }


    }

    file.close();
    return true;

}


void save_bookings(const booking bookings[], int booking_count)
{
    ofstream file("bookings.txt");
    if (!file.is_open())
    {
        cout << "Error opening this file" << endl;
        return;
    }
    file << booking_count << endl;
    for (int i = 0; i < booking_count;i++)
    {
        file << bookings[i].customer_name << endl
            << bookings[i].ID << endl
            << bookings[i].show_ID << endl
            << bookings[i].status << endl
            << bookings[i].total_price << endl
            << bookings[i].number_of_seats << endl;
        for (int x = 0;x < ROWS;x++)
        {
            for (int y = 0;y < COLS;y++)
            {
                file << bookings[i].booked_seats[x][y] << " ";
            }
            file << endl;
        }

    }
    file.close();
}

bool load_bookings(booking bookings[], int& booking_count)
{
    ifstream file("bookings.txt");
    if (!file.is_open())
    {
        return false;
    }
    file >> booking_count;
    if (file.fail() || booking_count<0 || booking_count> MAX_BOOKINGS)
    {
        booking_count = 0;
        return false;
    }
    for (int i = 0; i < booking_count;i++)
    {
        getline(file >> ws, bookings[i].customer_name);
        file >> bookings[i].ID
            >> bookings[i].show_ID
            >> bookings[i].status
            >> bookings[i].total_price
            >> bookings[i].number_of_seats;
        for (int x = 0;x < ROWS;x++)
        {
            for (int y = 0;y < COLS;y++)
            {
                file >> bookings[i].booked_seats[x][y];
            }
        }

        if (file.fail())
        {
            booking_count = 0;
            return false;
        }
    }
    file.close();
    return true;
}

void save_users(const users user_list[], int user_count)
{
    ofstream file("users.txt");
    if (!file.is_open())
    {
        cout << "Error opening this file " << endl;
        return;
    }
    file << user_count << endl;
    for (int f = 0;f < user_count; f++)
    {
        file << user_list[f].ID << endl
            << user_list[f].user << endl
            << user_list[f].password << endl
            << user_list[f].user_type << endl;
    }
    file.close();
}
bool load_users(users user_list[], int& user_count)
{
    ifstream file("users.txt");
    if (!file.is_open())
    {
        return false;
    }
    file >> user_count;
    if (file.fail() || user_count<0 || user_count> MAX_USERS)
    {
        user_count = 0;
        return false;
    }
    for (int i = 0; i < user_count;i++)
    {
        file >> user_list[i].ID;
        getline(file >> ws, user_list[i].user);
        getline(file >> ws, user_list[i].password);
        file >> user_list[i].user_type;

        if (file.fail())
        {
            user_count = 0;
            return false;
        }

    }
    file.close();
    return true;
}

void rebuild_seat_maps(show shows[], int show_count, const booking bookings[], int booking_count)
{
    // TO MAKE ALL SEATS AVAILABLE FOR COSTUMERS TO BOOK 
    for (int i = 0; i < show_count; i++)
    {
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0;c < COLS;c++)
            {
                shows[i].seat_map[r][c] = 'O';

            }
        }
    }


    //3ayzeen nebda2 neshof el booking ba2a w kda 
    for (int i = 0; i < booking_count; i++)
    {
        if (bookings[i].status == true)
        {
            for (int j = 0; j < show_count; j++)
            {
                if (bookings[i].show_ID == shows[j].ID)
                {
                    for (int r = 0;r < ROWS;r++)
                    {
                        for (int c = 0;c < COLS; c++)
                        {
                            if (bookings[i].booked_seats[r][c] == true)
                            {
                                shows[j].seat_map[r][c] = 'X';
                            }
                        }
                    }
                }
            }
        }
    }

}