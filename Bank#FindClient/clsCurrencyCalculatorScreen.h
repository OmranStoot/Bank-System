#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include "clsSreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsCurrencyCalculatorScreen : public clsSreen
{
    static clsCurrency _GetCurrency(string Message) {
        string CurrencyCode;
        cout << Message << endl;

        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency is not found, choose another one: ";
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        return Currency;

    }

    static float _ReadRate(string Message)
    {
        cout << Message;
        float NewRate = 0;

        NewRate = clsInputValidate::ReadDblNumber();
        return NewRate;
    }

    static float _ReadAmount()
    {
        cout << "Enter Amount to Exchange: ";
        float Amount = 0;

        Amount = clsInputValidate::ReadDblNumber();
        return Amount;
    }

    static void _PrintCurrencyCard(clsCurrency Currency, string Title)
    {
        cout << Title << endl;
        cout << "_____________________________\n";
        cout << "\nCountry    : " << Currency.Country();
        cout << "\nCode       : " << Currency.CurrencyCode();
        cout << "\nName       : " << Currency.CurrencyName();
        cout << "\nRate(1$) = : " << Currency.Rate();

        cout << "\n_____________________________\n";

    }

    static float _ConvertCurrenyToUSD(clsCurrency CurrencyFrom, float Amount) {
        float Result = 0.0;
        Result = Amount / CurrencyFrom.Rate();
        return Result;
    }

    static float _ConvertUSDToCurrency(clsCurrency CurrencyTo, float Amount) {
        float Result = 0.0;
        Result = Amount * CurrencyTo.Rate();
        return Result;

    }

    static float _ConvertCurrencyToAnotherCurrency(clsCurrency CurrencyFrom, clsCurrency CurrencyTo, float Amount) {
        float Result = 0.0;
        float CurrencyInUSD = _ConvertCurrenyToUSD(CurrencyFrom, Amount);
        Result = CurrencyInUSD * CurrencyTo.Rate();
        return Result;

    }

    static float _CurrencyCalc(clsCurrency CurrencyFrom, clsCurrency CurrencyTo, float Amount) {
        float Result = 0.0;
        if (CurrencyFrom.CurrencyCode() == "USD") {
            _ConvertCurrenyToUSD(CurrencyFrom, Amount);
        }
        else if (CurrencyTo.CurrencyCode() == "USD") {
            _ConvertUSDToCurrency(CurrencyTo, Amount);

        }
        else {
            _ConvertCurrencyToAnotherCurrency(CurrencyFrom, CurrencyTo, Amount);
        }

    }

    static void _PrintCalculationsResults(float Amount, clsCurrency CurrencyFrom, clsCurrency CurrencyTo) {
        _PrintCurrencyCard(CurrencyFrom, "Convert From: ");

        float AmountInUSD = CurrencyFrom.ConvertToUSD(Amount);

        cout << Amount << " " << CurrencyFrom.CurrencyCode() <<
            " = " << AmountInUSD << " USD\n";

        if (CurrencyTo.CurrencyCode() == "USD") {
            return;
        }

        cout << "\nConverting from USD to: \n";

        _PrintCurrencyCard(CurrencyTo, "To:");

        float AmountInCurrencyTo = CurrencyFrom.ConvertToOtherCurrency(Amount, CurrencyTo);

        cout << Amount << " " << CurrencyFrom.CurrencyCode()
            << " = " << AmountInCurrencyTo << " " << CurrencyTo.CurrencyCode();
    }

public: 
    static void ShowCurrecnyCalculatorScreen() {
        char Continue = 'y';

        while (Continue == 'y' || Continue == 'Y') {
            system("cls");
            _DrawScreenHeader("Currency Calculator Screen");
            
            clsCurrency CurrencyFrom = _GetCurrency("Please Enter Currency 1 Code : ");

            clsCurrency CurrencyTo = _GetCurrency("Please Enter Currency 2 Code : ");

            float Amount = _ReadAmount();

            _PrintCalculationsResults(Amount, CurrencyFrom, CurrencyTo);

            cout << "\n\nDo you want to perform another calculation y/n ? ";
            cin >> Continue;
        }

    }
};

