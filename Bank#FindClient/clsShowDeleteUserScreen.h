#pragma once

#include <iostream>
#include<iomanip>
#include "clsSreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"

using namespace std;

class clsShowDeleteUserScreen : protected clsSreen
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
	static void ShowDeleteUser() {
		string Title = "\t  Delete user Screen";
		_DrawScreenHeader(Title);
		string UserName = "";
		cout << "Please Enter a UserName : ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName)) {
			cout << "\nUserName NOT found, Please Enter a correct UserName!!! ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);
		_PrintUser(User);

		char Answer = 'N';
		cout << "\nAre you sure you want to delete this user ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y') {
			User.Delete(UserName);
			_PrintUser(User);
			cout << "\nUser Deleted Seccessfully\n";
		}
		else {
			cout << "\nOpration Cancaled\n";
		}

	}
};

