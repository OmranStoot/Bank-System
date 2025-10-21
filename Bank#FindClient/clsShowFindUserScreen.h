#pragma once

#include <iostream>
#include <iomanip>
#include "clsSreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"

using namespace std;

class clsShowFindUserScreen : protected clsSreen
{
	static void _PrintUser(clsUser User)
	{
		cout << "\User Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << User.FirstName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.FullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.Phone;
		cout << "\nUserName    : " << User.UserName;
		cout << "\nPassword    : " << User.Password;
		cout << "\Permissions  : " << User.Permissions;
		cout << "\n___________________\n";

	}
public:
	static void ShowFindUser() {
		string Title = "\t Find User Screen";
		_DrawScreenHeader(Title);
		string UserName = "";
		cout << "Please Enter a UserName : ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName)) {
			cout << "\nUserName NOT found, Please Enter a correct UserName!!! ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);
		if (!User.IsEmpty())
			cout << "\User Found :-)\n";
		else
			cout << "\User Was Not Found :-(\n";

		_PrintUser(User);

	}

};

