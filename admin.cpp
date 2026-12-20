// Phase 1: Admin team (A1, A2, A3).
// A1 + A2 merged from the Project_A3.cpp prototype and the pushed Cinema_app version.
// Every function here matches the declarations in cinema_app.h.
#include "cinema_app.h"
#include <iomanip>
#include <fstream>
using namespace std;

// ---------- A1 + A2: dashboard, movies, shows ----------
static bool blank(const string& s) { return s.find_first_not_of(" \t\r\n") == string::npos; }

// Menu screens from the prototype: each prints its menu and returns the choice.
// 5ode balek el choice dah howa elle hta5deeh mn function el dashboard lamma t3ml return
// (0 = Back / Log out in every menu, same as the other screens in the program)
static int dashboard() {
	cout << "\n==========================================\n";
	cout << "        CINEMA BOOKING - ADMIN PANEL\n";
	cout << "==========================================\n";
	cout << "  Logged in as: Admin" << "\n\n";

	// Options
	cout << "  1. Manage Movies and Shows\n";
	cout << "  2. View Reports\n";
	cout << "  0. Log out\n\n";
	return read_int("  Choice: ", 0, 2);   // read_int re-asks on letters or out of range
}

static int Movies_Shows() {
	cout << "\n------------------------------------\n";
	cout << "     MANAGE MOVIES AND SHOWS\n";
	cout << "------------------------------------\n";
	cout << "  1. Add a new movie\n";
	cout << "  2. Add a new show\n";
	cout << "  3. View all movies and shows\n";
	cout << "  0. Back\n\n";
	return read_int("  Choice: ", 0, 3);
}

//REPORT display
static int report() {
	cout << "\n------------------------------------\n";
	cout << "              REPORTS\n";
	cout << "------------------------------------\n";
	cout << "  1. Occupancy report\n";
	cout << "  2. Total revenue report\n";
	cout << "  0. Back\n\n";
	return read_int("  Choice: ", 0, 2);
}

// el menus ely fo2 btraga3 el choice, el 3 functions dol bye3mlo el if conditions
void admin_dashboard(movie movies[], int& movie_count, show shows[], int& show_count,
	const booking bookings[], int booking_count) {
	int choice = -1;
	while (choice != 0) {
		choice = dashboard();
		if (choice == 1) manage_movies_menu(movies, movie_count, shows, show_count);
		else if (choice == 2) reports_menu(movies, movie_count, shows, show_count, bookings, booking_count);
	}
	cout << "Logged out.\n";
}

void manage_movies_menu(movie movies[], int& movie_count, show shows[], int& show_count) {
	int choice = -1;
	while (choice != 0) {
		choice = Movies_Shows();
		if (choice == 1) add_movie_console(movies, movie_count);
		else if (choice == 2) add_show_console(shows, show_count, movies, movie_count);
		else if (choice == 3) list_movies_and_shows(movies, movie_count, shows, show_count);
	}
}

void reports_menu(const movie movies[], int movie_count, const show shows[], int show_count,
	const booking bookings[], int booking_count) {
	int choice = -1;
	while (choice != 0) {
		choice = report();
		if (choice == 1) occupancy_report(shows, show_count, movies, movie_count);
		else if (choice == 2) revenue_report(bookings, booking_count, shows, show_count, movies, movie_count);
	}
}

// ---------- A1 ----------
//Add Movies
result add_movie(movie movies[], int& movie_count, string title, string genre,
	int duration, int ticket_price) {
	if (movie_count >= MAX_MOVIES) return FULL;   // el array full, ma-n3melsh add
	if (blank(title) || blank(genre) || duration <= 0 || ticket_price <= 0) return INVALID;
	int id = (movie_count == 0) ? 1 : movies[movie_count - 1].ID + 1;   // next ID (last ID + 1, so loaded files never repeat an ID)
	movies[movie_count] = { id, title, genre, duration, ticket_price };
	movie_count++;   // nafs sabb enn el indecis a2al mn el size w ana 3ayza asta5dem el size
	return OK;
}

void add_movie_console(movie movies[], int& movie_count) {
	cout << "\n=== Add a Movie ===\n";
	string title = read_line("Title: ");
	string genre = read_line("Genre: ");
	int duration = read_int("Duration (minutes): ", 1, 600);
	int price = read_int("Ticket price: ", 1, 100000);
	result res = add_movie(movies, movie_count, title, genre, duration, price);
	if (res == OK) {
		cout << "Movie added with ID " << movies[movie_count - 1].ID << ".\n";
		save_movies(movies, movie_count);   // save right after the change
	}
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

// the prototype's Display_movies_shows
void list_movies_and_shows(const movie movies[], int movie_count, const show shows[], int show_count) {
	cout << left;                       // align text to the left (fe bdayet kol setw)
	cout << "\n================ MOVIES =================\n";
	cout << setw(5) << "ID"
		<< setw(20) << "Title"
		<< setw(12) << "Genre"
		<< setw(18) << "Duration (min)"
		<< "Price\n";
	cout << "------------------------------------------------\n";

	//for loops for priting Movies
	for (int i = 0; i < movie_count; i++) {
		cout << setw(5) << movies[i].ID
			<< setw(20) << movies[i].title
			<< setw(12) << movies[i].genre
			<< setw(18) << movies[i].duration
			<< movies[i].ticket_price
			<< endl;
	}

	//for loops for printing shows
	cout << left;
	cout << "\n================ SHOWS =================\n";
	cout << setw(5) << "ID"
		<< setw(20) << "Movie"
		<< setw(7) << "Hall"
		<< setw(12) << "Date"
		<< "Time\n";
	cout << "------------------------------------------------\n";

	for (int i = 0; i < show_count; i++) {
		cout << setw(5) << shows[i].ID;

		//loop for printing the name of the movie
		string name = "?";
		for (int j = 0; j < movie_count; j++) {
			if (shows[i].movie_ID == movies[j].ID) {
				name = movies[j].title;
				break;
			}
		}
		cout << setw(20) << name;

		cout << setw(7) << shows[i].hall_number
			<< setw(12) << (to_string(shows[i].day) + "/" + to_string(shows[i].month) + "/" + to_string(shows[i].year))
			<< format_time(shows[i].show_time_hrs, shows[i].show_time_min)
			<< endl;
	}
	cout << right;   // put the alignment back for the rest of the program
}

// ---------- A2 ----------
//Add Shows
//First checker
// 1- (If movie exists): find_movie() in core.cpp does the prototype's movie_exist()
//    34an yraga3le el index w ana h3raf ageeb alba2e

// 2- (if time valid)
static bool time_valid(int hour, int min) {
	if (hour < 0 || hour > 23 || min > 59 || min < 0) {
		return false;
	}
	return true;
}

// 3- (if hall clashes) - the prototype returned false on a clash, the header wants true.
//    Compares the two time ranges (start .. start + duration) on the same hall and date.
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

//Second add shows
result add_show(show shows[], int& show_count, const movie movies[], int movie_count,
	int movie_ID, int hall_number, int day, int month, int year, int hrs, int min) {
	int m = find_movie(movies, movie_count, movie_ID);
	if (m == -1) return NOT_FOUND;
	if (show_count >= MAX_SHOWS) return FULL;   // el array full, ma-n3melsh add
	if (!time_valid(hrs, min) || hall_number < 1
		|| day < 1 || day > 31 || month < 1 || month > 12 || year < 2000) return INVALID;
	if (hall_clashes(shows, show_count, movies, movie_count, hall_number, day, month, year,
		hrs, min, movies[m].duration)) return CLASH;
	show& s = shows[show_count];
	s.ID = (show_count == 0) ? 1 : shows[show_count - 1].ID + 1;
	s.movie_ID = movie_ID; s.hall_number = hall_number;
	s.day = day; s.month = month; s.year = year;
	s.show_time_hrs = hrs; s.show_time_min = min;
	init_seats(s);   // Initialize Seat Map (all 'O')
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
	if (res == OK) {
		cout << "Show added with ID " << shows[show_count - 1].ID << ".\n";
		save_shows(shows, show_count);   // save right after the change
	}
	else if (res == NOT_FOUND) cout << "No movie with that ID.\n";
	else if (res == FULL) cout << "Cannot add: show limit reached.\n";
	else if (res == CLASH) cout << "That hall is already in use at that time.\n";
	else cout << "Invalid date or time.\n";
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
				int free_seats = count_free_seats(shows[i]);   // spec: booked, free AND percentage
				cout << "BOOKED SEATS :" << endl << ROWS * COLS - free_seats << endl;
				cout << "FREE SEATS :" << endl << free_seats << endl;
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