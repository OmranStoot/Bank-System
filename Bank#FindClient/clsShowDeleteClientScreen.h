#pragma once

#include <iostream>
#include "clsSreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;



class clsShowDeleteClientScreen : protected clsSreen
{
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << Client.FirstName;
		cout << "\nLastName    : " << Client.LastName;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nPassword    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}
public:
	static void DeleteClient() {
		if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
		{
			return;
		}

		_DrawScreenHeader("\t  Delete Client Screen");
		string AccountNumber = "";
		cout << "Please Enter account Number : ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAccount number is NOT found, choose another one: ";

			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		char Answer = 'N';
		cout << "\nAre you sure you want to delete this client Y/N ?";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y') {
			if (Client.Delete(AccountNumber)) {
				cout << "Client Deleted Successfully :-)\n";
				_PrintClient(Client);
			}
			else
				cout << "Client didn't delete :-(\n";
		}

	}

};

