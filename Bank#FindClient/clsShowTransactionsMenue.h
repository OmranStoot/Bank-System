#pragma once
#include <iostream>
#include <iomanip>
#include "clsSreen.h"
#include "clsInputValidate.h"
#include "clsShowMainMenuScreen.h"
#include "clsShowDepositScreen.h"
#include "clsShowWithdraw.h"
#include "clsShowTotalBalancesScreen.h"
#include "clsTransferScreen.h";
#include "clsBankClient.h"
#include "Global.h"
#include "clsUser.h"
#include "clsTransferLogScreen.h"


using namespace std;
class clsShowTransactionsMenue : protected clsSreen
{
	enum enTransactionsOptions {
		eDeposit = 1, eWithdraw = 2, eTotalBalance = 3, eTransfer = 4, eTransferLog = 5, eMainMenue = 6
	};

	static void _GoBackToTransactionsMenue() {
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

		system("pause>0");
		ShowTransactionsMenue();

	}

	static short _ReadTransactionsOption() {
		cout << setw(40) << left << "" << "Choose what do you want 1 to 6 ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 6);
		return Choice;
	}

	static void _ShowDepositScreen() {
		clsShowDepositScreen::ShowDepositScreen();
	}

	static void _ShowWithdrawScreen() {
		clsShowWithdraw::ShowWithdrawScreen();
	}

	static void _ShowTotalBalancesScreen() {
		clsShowTotalBalancesScreen::ShowTotalBalances();
	}

	static void _ShowTransferScreen() {
		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTransferLogScreen() {
		clsTransferLogScreen::ShowTransferLogScreen();
	}

	static void _PerfromTransactionsOption(enTransactionsOptions TransactionsOptions) {
		switch (TransactionsOptions)
		{
		case clsShowTransactionsMenue::eDeposit: {
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionsMenue();
			break;
		}
		case clsShowTransactionsMenue::eWithdraw: {
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionsMenue();
			break;
		}	
		case clsShowTransactionsMenue::eTotalBalance: {
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionsMenue();
			break;
		}
		case clsShowTransactionsMenue::eTransfer: {
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionsMenue();
		}

		case clsShowTransactionsMenue::eTransferLog: {
			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionsMenue();
		}

		case clsShowTransactionsMenue::eMainMenue: {
			break;
		}
			
		default:
			break;
		}
	}

public :
	static void ShowTransactionsMenue()
	{

		if (!CheckAccessRights(clsUser::enPermissions::pTranactions))
		{
			return;// this will exit the function and it will not continue
		}

		system("cls");
		_DrawScreenHeader("\tTransactions Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t  Transactions Menue\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] Deposit.\n";
		cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
		cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
		cout << setw(37) << left << "" << "\t[4] Transfer.\n";
		cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
		cout << setw(37) << left << "" << "===========================================\n";

		_PerfromTransactionsOption((enTransactionsOptions)_ReadTransactionsOption());
	}
};

