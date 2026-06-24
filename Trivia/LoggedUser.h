#pragma once

#include <string>


class LoggedUser {
public:
	LoggedUser() = default;
	LoggedUser(std::string username);
	std::string getUserName() const;

private:
	std::string m_username;
};

bool operator==(const LoggedUser& a, const LoggedUser& b);
