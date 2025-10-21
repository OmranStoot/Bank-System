#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsUtil.h"
using namespace std;

class clsUser : public clsPerson
{
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;

	string _UserName = "";
	string _Password = "";
	int _Permissions;
	bool MarkForDelete = false;


	string _PrepareLogInRecord(string Seperator = "#//#") {
		string LoginRecord = "";
		LoginRecord += clsDate::GetSystemDateTimeString() + Seperator;
		LoginRecord += _UserName + Seperator;
		LoginRecord += _Password + Seperator;
		LoginRecord += to_string(_Permissions);
		return LoginRecord;

	 }


	static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#")
	{
		vector<string> vUserData;
		vUserData = clsString::Split(Line, Seperator);

		return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],
			vUserData[3], vUserData[4], clsUtil::DecryptText(vUserData[5], 3), stoi(vUserData[6]));

	}

	static string _ConvertUserObjectToLine(clsUser User, string Seperator = "#//#") {
		string stUserRecord = "";
		stUserRecord += User.FirstName + Seperator;
		stUserRecord += User.LastName + Seperator;
		stUserRecord += User.Email + Seperator;
		stUserRecord += User.Phone + Seperator;
		stUserRecord += User.UserName + Seperator;
		stUserRecord += clsUtil::EncryptText(User.Password, 3) + Seperator;
		stUserRecord += to_string(User.Permissions);

		return stUserRecord;

	}

	static clsUser _GetEmptyUserObject() {
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector <clsUser> _LoadDataUsersFromFile() {
		vector <clsUser> vUsers;
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsUser User = _ConvertLinetoUserObject(Line);
				vUsers.push_back(User);
			}
			MyFile.close();
		}
		return vUsers;
	}

	static void _SaveDataUsersToFile(vector <clsUser> vUsers) {
		fstream MyFile;

		MyFile.open("Users.txt", ios::out);

		string DataLine;

		if(MyFile.is_open()) {
			for (clsUser& U : vUsers) {
				if (U.MarkForDelete == false) {
					DataLine = _ConvertUserObjectToLine(U);
					MyFile << DataLine << endl;

				}
			}
			MyFile.close();
		}


	}

	void _Update() {
		vector <clsUser> _vUsers = _LoadDataUsersFromFile();

		for (clsUser& U : _vUsers) {
			if (U.UserName == UserName) {
				U = *this;
				break;

			}
		}
		_SaveDataUsersToFile(_vUsers);
	}

	void _AddNew() {
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

public:
	clsUser(enMode Mode, string FirstName, string LastName,
		string Email, string Phone, string UserName,
		string Password, int Permissions) :
		clsPerson(FirstName, LastName, Email, Phone) {
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
	}

	enum enPermissions {
		eAll = -1, pListClients = 1, pAddNewClient = 2,
		pDeleteClient = 4, pUpdateClient = 8, pFindClient = 16,
		pTranactions = 32, pRegisterLogin = 64 , pManageUsers = 128
	};	

	struct stLoginRegisterRecord {
		string DateTime;
		string UserName;
		string Password;
		int Permissions;
	};

	static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string Seperator = "#//#") {
		stLoginRegisterRecord LoginRegisterRecord;
		vector<string> LoginRegisterRecordDataLine = clsString::Split(Line, Seperator);
		LoginRegisterRecord.DateTime = LoginRegisterRecordDataLine[0];
		LoginRegisterRecord.UserName = LoginRegisterRecordDataLine[1];
		LoginRegisterRecord.Password = clsUtil::DecryptText(LoginRegisterRecordDataLine[2], 3);
		LoginRegisterRecord.Permissions = stoi(LoginRegisterRecordDataLine[3]);

		return LoginRegisterRecord;

	}


	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	void SetUserName(string UserName) {
		_UserName = UserName;
	}

	string GetUserName() {
		return _UserName;
	}

	__declspec(property(put = SetUserName, get = GetUserName)) string UserName;

	void SetPassword(string Password) {
		_Password = Password;
	}

	string GetPassword() {
		return _Password;
	}

	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(short Permissions) {
		_Permissions = Permissions;
	}

	int GetPermissions() {
		return _Permissions;
	}

	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

    static clsUser Find(string UserName)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.UserName == UserName)
                {
                    MyFile.close();
                    return User;
                }
            }

            MyFile.close();

        }

        return _GetEmptyUserObject();
    }

	static clsUser Find(string UserName, string Password)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.UserName == UserName && User.Password == Password)
				{
					MyFile.close();
					return User;
				}
			}

			MyFile.close();

		}

		return _GetEmptyUserObject();
	}

	static bool IsUserExist(string UserName) {
		clsUser User = clsUser::Find(UserName);
		return (!User.IsEmpty());
	}

	enum enSaveResults {evFaildEmptyObject = 1, evSuccedded = 2, svFaildUserNameExists = 3};

	enSaveResults Save() {
		switch (_Mode)
		{
		case clsUser::EmptyMode: {
			return enSaveResults::evFaildEmptyObject;
		}
		case clsUser::UpdateMode: {
			_Update();
			return enSaveResults::evSuccedded;
		}
		case clsUser::AddNewMode: {
			if(clsUser::IsUserExist(_UserName)) {
				return enSaveResults::svFaildUserNameExists;
		}
			else {
			_AddNew();
			_Mode = enMode::UpdateMode;
			return enSaveResults::evSuccedded;
			}
		}
		}
	}

	static clsUser GetAddNewUserObject(string UserName) {
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}

	bool Delete(string UserName) {
		vector<clsUser> vUsers = _LoadDataUsersFromFile();
		for (clsUser& U : vUsers) {
			if (U.UserName == UserName) {
				U.MarkForDelete = true;
				break;
			}
		}
		_SaveDataUsersToFile(vUsers);
		*this = _GetEmptyUserObject();
		return true;
	}

	static vector <clsUser> GetUsersList() {
		return _LoadDataUsersFromFile();
	}

	bool CheckAccessPermission(enPermissions Permission) {
		if (this->Permissions == enPermissions::eAll)
			return true;
		if ((Permission & this->Permissions) == Permission)
			return true;
		else
			return false;
	}

	 void RegisterLogin() {
		 string DataLine = _PrepareLogInRecord();
		fstream MyFile;
		MyFile.open("LoginRegister.txt", ios::out | ios::app);
		if (MyFile.is_open()) {
			MyFile << DataLine << endl;
			MyFile.close();
		}
	}

	 static  vector <stLoginRegisterRecord> GetLoginRegisterList()
	 {
		 vector <stLoginRegisterRecord> vLoginRegisterRecord;

		 fstream MyFile;
		 MyFile.open("LoginRegister.txt", ios::in);//read Mode

		 if (MyFile.is_open())
		 {

			 string Line;

			 stLoginRegisterRecord LoginRegisterRecord;

			 while (getline(MyFile, Line))
			 {

				 LoginRegisterRecord = _ConvertLoginRegisterLineToRecord(Line);

				 vLoginRegisterRecord.push_back(LoginRegisterRecord);

			 }

			 MyFile.close();

		 }

		 return vLoginRegisterRecord;

	 }

};

