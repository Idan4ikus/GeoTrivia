#pragma once
#include"IncludeMaster.h"



class RoomManager {
public:
	RoomManager();
	Room& createRoom(std::string loggeduser, RoomData roomdata);
	void deleteRoom(int ID);
	unsigned int getRoomState(int ID);
	std::vector<RoomData> getRooms();
	Room& getRoom(int ID);
	void startGame(int ID);
private:
	static int roomid;
	std::map<int,Room> m_rooms;
};
