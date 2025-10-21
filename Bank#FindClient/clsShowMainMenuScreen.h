#pragma once

#include <iostream>
#include <iomanip>
#include "clsSreen.h"
#include "clsInputValidate.h"
#include "clsShowAllClientsScreen.h"
#include "clsShowAddNewClientsScreen.h"
#include "clsShowDeleteClientScreen.h"
#include "clsShowUpdateClientScreen.h"
#include "clsShowFindClientScreen.h"
#include "clsShowTransactionsMenue.h"
#include "clsShowManageUserScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchangeMainScreen.h"
#include "clsUser.h"
#include "Global.h"

using namespace std;

class clsShowMainMenueScreen : protected clsSreen
{
private:
	enum enMainMenueOptions {
		eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
		eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
		eManageUsers = 7, eLoginRegister = 8, eCurrency = 9 ,eExit = 10
	};

	static short _ReadMainMenueOption() {
		cout << setw(37) << left << "" << "Choose what do you want 1 to 10 ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 10);
		return Choice;
	}

	static  void _GoBackToMainMenue()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

		system("pause>0");
		ShowMainMunue();
	}

	static void _ShowAllClientsScreen() {
		clsShowAllClientsScreen::ShowClientsList();
	}

	static void _ShowAddNewClientsScreen() {
		clsShowAddNewClientsScreen::AddNewClient();
	}

	static void _ShowDeleteClientScreen() {
		clsShowDeleteClientScreen::DeleteClient();
	}

	static void _ShowUpdateClientScreen() {
		clsUpdateClientScreen::UpdateClient();
	}

	static void _ShowFindClientScreen() {
		clsShowFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTransactionsMenue()
	{
		clsShowTransactionsMenue::ShowTransactionsMenue();

	}

	static void _ShowManageUsersMenue()
	{
		clsManageUsersScreen::ShowManageUsersMenue();

	}

	static void _ShowLoginRegisterScreen() {
		clsLoginRegisterScreen::ShowLoginRegisterScreen();
	}

	static void _ShowCurrencyScreen() {
		clsCurrencyExchangeMainScreen::ShowCurrenciesMenue();
	}
		 
	static void _Logout()
	{        
		CurrentUser = clsUser::Find("", "");

	}

	static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
	{
		switch (MainMenueOption)
		{
		case enMainMenueOptions::eListClients:
			system("cls");
			_ShowAllClientsScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eAddNewClient:
			system("cls");
			_ShowAddNewClientsScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eDeleteClient:
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eUpdateClient:
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eFindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eShowTransactionsMenue:
			system("cls");
			_ShowTransactionsMenue();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eManageUsers:
			system("cls");
			_ShowManageUsersMenue();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eLoginRegister:
			system("cls");
			_ShowLoginRegisterScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eCurrency:
			system("cls");
			_ShowCurrencyScreen();
			_GoBackToMainMenue();
			break;
		case enMainMenueOptions::eExit:
			system("cls");
			_Logout();
			break;

		}

	}


public:
	static void ShowMainMunue() {
		system("cls");
		_DrawScreenHeader("\t\tMain Menu");
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
		cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
		cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
		cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
		cout << setw(37) << left << "" << "\t[5] Find Client.\n";
		cout << setw(37) << left << "" << "\t[6] Transactions.\n";
		cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
		cout << setw(37) << left << "" << "\t[8] Login Register.\n";
		cout << setw(37) << left << "" << "\t[9] Currency Exchange.\n";
		cout << setw(37) << left << "" << "\t[10] Logout.\n";

		cout << setw(37) << left << "" << "===========================================\n";
		_PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
	}
};
