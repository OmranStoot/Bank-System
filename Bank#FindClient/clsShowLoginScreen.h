#pragma once

#pragma once
#include <iostream>
#include <iomanip>
#include "Global.h"
#include "clsSreen.h"
#include "clsInputValidate.h"
#include "clsShowMainMenuScreen.h"
#include "clsUser.h"

using namespace std;
class clsShowLoginScreen : protected clsSreen
{

	static bool _Login() {
		bool LoginFalid = false;
		string UserName, Password;
		short FailedLoginCount = 0;
		do {
			if (LoginFalid) {
				++FailedLoginCount;
				cout << "\nInvalid UserName, Password (Try Again)\n";
				cout << "You have " << (3-FailedLoginCount) << " Trials to login.\n\n";
			}		

			if (FailedLoginCount == 3) {
				cout << "\nYour are Locked after 3 falid trials\n";
				return false;
			}

			cout << "Please Enter UserName : ";
			UserName = clsInputValidate::ReadString();

			cout << "Please Enter Password : ";
			Password = clsInputValidate::ReadString();

			CurrentUser = clsUser::Find(UserName, Password);

			LoginFalid = CurrentUser.IsEmpty();


		} while (LoginFalid);
			
		CurrentUser.RegisterLogin();
		clsShowMainMenueScreen::ShowMainMunue();
		return true;

	}

public:
	static bool ShowLoginScreen() {
		system("cls");
		_DrawScreenHeader("\t Login Screen");
		return _Login();
	}


};

