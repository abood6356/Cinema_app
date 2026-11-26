#pragma once

#include <iostream>
#include <string>

const int MAX_USERS = 10;
const int MAX_TEAMS = 16;
const int MAX_PLAYERS = MAX_TEAMS * 22;
const int MAX_MATCHES = (MAX_TEAMS * (MAX_TEAMS - 1)) / 2;

struct Team {
	int ID;
	std::string name;
	std::string city;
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
	std::string name;
	int teamID;
	int shirtnumber;
	int goals;
};

struct Match {
	int ID;
	int hometeamID;
	int awayteamID;
	int weeknumber;
	int homegoals;
	int awaygoals;
	std::string status; //"Scheduled" or "Played"
};

struct User {
	bool type; //type=1 for admin, type=0 for fan
	int ID;
	std::string name;
	std::string password;
};