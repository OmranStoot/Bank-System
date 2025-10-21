#include <iostream>
#include <iomanip>
#include "clsSreen.h"
#include "clsBankClient.h"

using namespace std;
#pragma once
class clsShowAllClientsScreen : protected clsSreen
{
	static void _PrintClientRecordLine(clsBankClient Client) {
		cout << left;
		cout << setw(8) << "" << "| " << setw(15) << Client.AccountNumber();
		cout << "| " << setw(20) << Client.FullName();
		cout << "| " << setw(12) << Client.Phone;
		cout << "| " << setw(20) << Client.Email;
		cout << "| " << setw(10) << Client.PinCode;
		cout << "| " << setw(12) << Client.AccountBalance;
		cout << endl;
	}
public:
	static void ShowClientsList() {
		if (!CheckAccessRights(clsUser::enPermissions::pListClients))
		{
			return;
		}
		vector <clsBankClient> vClients = clsBankClient::GetClientsList();
		string Title = "\t  Client List Screen";
		string SubTitle = "\t    (" + to_string(vClients.size()) + ") Client(s).";
		_DrawScreenHeader(Title, SubTitle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		cout << left;
		cout << setw(8) << "" << "| " << setw(15) << "Account Number";
		cout << "| " << setw(20) << "Client Name";
		cout << "| " << setw(12) << "Phone";
		cout << "| " << setw(20) << "Email";
		cout << "| " << setw(10) << "PinCode";
		cout << "| " << setw(12) << "Balance";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		if (vClients.size() == 0)
			cout << "\t\t\t\tNo Clients available In the system!";
		else {
			for (clsBankClient& Client : vClients) {
				_PrintClientRecordLine(Client);
			}
		}

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
	}

};

