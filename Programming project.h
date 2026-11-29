#pragma once

#include <iostream>
#include <string>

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
	int show_time_hrs;
	int show_time_min;
	char seat_map[5][8];
};

struct booking {
	int ID;
	std::string customer_name;
	int show_ID;
	bool booked_seats[5][8]; //1 for booked, 0 for not booked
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

