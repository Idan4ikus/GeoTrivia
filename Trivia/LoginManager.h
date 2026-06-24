#pragma once
#include "IncludeMaster.h"

#include "LoggedUser.h"

#include"IDataBase.h"



enum AnswewrCodes {
	SUCSSED = 1,
	FAILED = 0
};
class LoginManager {
public:
	LoginManager(IDataBase* data);
	SignupResponse signup(std::string username, std::string password, std::string email, std::string address, std::string phone, std::string dateofbirth);
	LoginResponse login(std::string username, std::string password);
	LoggedUser* getUser(std::string username);
	void logout(std::string username);
	bool checkPassword(std::string password);
	bool checkEmail(std::string email);
	bool checkAddress(std::string address);
	bool checkPhone(std::string phone);
	bool checkDateOfBirth(std::string dateofbirth);
private:
	IDataBase* m_database;
	std::vector<LoggedUser> m_loggedUsers;


};
