#pragma once

#include <iostream>
#include <iomanip>
#include "clsSreen.h"
#include "clsUser.h"


using namespace std;
class clsShowListUsersScreen : public clsSreen
{

	static void PrintUserRecordLine(clsUser User) {
		cout << left;
		cout << setw(8) << "" << "| " << setw(15) << User.UserName;
		cout << "| " << setw(20) << User.FullName();
		cout << "| " << setw(12) << User.Phone;
		cout << "| " << setw(20) << User.Email;
		cout << "| " << setw(10) << User.Password;
		cout << "| " << setw(12) << User.Permissions;
		cout << endl;
	}
public:
	static void ShowUsersList() {
		vector <clsUser> vUsers = clsUser::GetUsersList();
		string Title = "\t  Users List Screen";
		string SubTitle = "\t    (" + to_string(vUsers.size()) + ") Users(s).";
		_DrawScreenHeader(Title, SubTitle);

		cout << setw(8) << left << "" << "\n\t___________________________________________________________";
		cout << "_________________________________________\n" << endl;
		cout << left;
		cout << setw(8) << "" << "| " << setw(15) << "UserName";
		cout << "| " << setw(20) << "Full Name";
		cout << "| " << setw(12) << "Phone";
		cout << "| " << setw(20) << "Email";
		cout << "| " << setw(10) << "Password";
		cout << "| " << setw(12) << "Permissions";
		cout << setw(8) << left << "" << "\n\t___________________________________________________________";
		cout << "_________________________________________\n" << endl;
		if (vUsers.size() == 0)
			cout << "\t\t\t\tNo Clients available In the system!";
		else {
			for (clsUser& User : vUsers) {
				PrintUserRecordLine(User);
			}
		}

		cout << setw(8) << left << "" << "\n\t___________________________________________________________";
		cout << "_________________________________________\n" << endl;
	}
};

