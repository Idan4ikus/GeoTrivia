#pragma once

#include <string>
#include <vector>


class LoggedUser;

struct RoomData {
	unsigned int id;
	std::string name;
	std::string roomAdmin;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	unsigned int status;
};

class Room {
public:
	Room() = default;
	Room(std::string usr, RoomData data);
	void addUser(std::string loggeduser);
	void removeUser(std::string loggeduser);
	std::vector<std::string> getAllUsers();
	int getIdOfRoom();
	unsigned int getStateOfRoom();
	RoomData getRoomData();
	void setState(unsigned int state);
private:
	RoomData m_roomData;
	std::vector<std::string> m_users;

};
