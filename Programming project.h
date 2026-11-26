#pragma once

#include <iostream>
using namespace std;
#include <string>

struct Team {
	int ID;
	string name;
	string city;
	int played;
	int wins;
	int draws;
	int losses;
	int goalsfor;
	int goalsagainst;
	int points;
};

struct Player {
	bool type; //type=1 for outfield players, type=0 for goalkeepers
	int ID;
	string name;
	int teamID;
	int shirtnumber;
	int goals;
};

struct Match {
	int hometeamID;
	int awayteamID;
	int weeknumber;
	int homegoals;
	int awaygoals;
	string status; //"Scheduled" or "Played"
};

struct User {
	bool type; //type=1 for admin, type=0 for fan
	int ID;
	string name;
	string password;
};