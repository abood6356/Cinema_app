#include "Programming project.h"
using namespace std;

int main()
{
	User users[MAX_USERS];
	int usercount;
	Team teams[MAX_TEAMS];
	int teamcount;
	Player players[MAX_PLAYERS];
	int playercount;
	Match matches[MAX_MATCHES];
	int matchcount;

	users[0] = { 1,1,"Admin","Admin123" }; //preset admin user ID=1
	users[1] = { 0,2,"Fan","Fan123" };     //preset fan user ID=2
	usercount = 2;

	return 0;
}
