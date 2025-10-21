#pragma once

#include <iostream>
#include<iomanip>
#include "clsSreen.h"
#include "clsUser.h"

using namespace std;
class clsShowAddUserScreen : protected clsSreen
{
	static void _ReadUserInfo(clsUser& User) {
		cout << "\nPlease Enter a New FirstName ";
		User.FirstName = clsInputValidate::ReadString();
		cout << "\nPlease Enter a New LastName ";
		User.LastName = clsInputValidate::ReadString();
		cout << "\nPlease Enter a New Email ";
		User.Email = clsInputValidate::ReadString();
		cout << "\nPlease Enter a New Phone ";
		User.Phone = clsInputValidate::ReadString();
		cout << "\nPlease Enter a New Password ";
		User.Password = clsInputValidate::ReadString();
		cout << "\nPlease Enter a New Permissions ";
		User.Permissions = _ReadPermissionsToSet();
	}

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

	static int _ReadPermissionsToSet() {
		int Permissions = 0;
		char Answer = 'N';           

		cout << "Do you Want To give full access y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			return -1;
		}

		cout << "Do you Want to give access to : \n";

		cout << "\nShow Client list y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			Permissions += clsUser::enPermissions::pListClients;
		}

		cout << "\nAdd New Client y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			Permissions += clsUser::enPermissions::pAddNewClient;
		}

		cout << "\nDelete Client  y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			Permissions += clsUser::enPermissions::pDeleteClient;
		}

		cout << "\nUpdate Client  y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			Permissions += clsUser::enPermissions::pUpdateClient;
		}

		cout << "\nFind Client y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			Permissions += clsUser::enPermissions::pFindClient;
		}

		cout << "\nTransactions y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			Permissions += clsUser::enPermissions::pTranactions;
		}

		cout << "\nManage Users y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			Permissions += clsUser::enPermissions::pManageUsers;
		}

		cout << "\nLogin Register y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			Permissions += clsUser::enPermissions::pRegisterLogin;
		}

		return Permissions;

	}
public:
	static void ShowAddNewUser() {
		string Title = "\t  Add user Screen";
		_DrawScreenHeader(Title);

		string UserName = "";
		cout << "Please Enter a UserName : ";
		UserName = clsInputValidate::ReadString();

		while (clsUser::IsUserExist(UserName)) {
			cout << "\nUserName NOT found, Please Enter a correct UserName!!! ";
			UserName = clsInputValidate::ReadString();
		}
		clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

		_ReadUserInfo(NewUser);

		clsUser::enSaveResults SaveResult;

		SaveResult = NewUser.Save();

		switch (SaveResult)
		{
		case  clsUser::enSaveResults::evSuccedded:
		{
			cout << "\User Addeded Successfully :-)\n";
			_PrintUser(NewUser);
			break;
		}
		case clsUser::enSaveResults::evFaildEmptyObject:
		{
			cout << "\nError User was not saved because it's Empty";
			break;

		}
		case clsUser::enSaveResults::svFaildUserNameExists:
		{
			cout << "\nError User was not saved because account number is used!\n";
			break;

		}
		}
	}
};

