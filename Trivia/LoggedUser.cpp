#include "LoggedUser.h"


// func creates logged user by username
LoggedUser::LoggedUser(std::string username)
{
	// put name inside this tiny user thing
	this->m_username = username;
}
// func returns logged username
std::string LoggedUser::getUserName() const 
{
	// give the name back
	return this->m_username;
}
// func compares logged users by username
bool operator==(const LoggedUser& a, const LoggedUser& b)
{
	// list search uses this compare
	// same name means same user here
	return a.getUserName() == b.getUserName();
}
