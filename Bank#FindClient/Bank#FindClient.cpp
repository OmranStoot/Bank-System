// Bank#FindClient.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsShowLoginScreen.h"



using namespace std;


int main()
{
	while (true) {
		if (!clsShowLoginScreen::ShowLoginScreen()) {
			break;
		}
	}


	system("pause>0");
}

