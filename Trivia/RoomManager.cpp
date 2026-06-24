#include "RoomManager.h"
#include <map>
#include <string>


int RoomManager::roomid = 1;
// func creates empty room manager
RoomManager::RoomManager()
{
}
// func creates room and stores it by id
Room& RoomManager::createRoom(std::string loggeduser, RoomData roomdata)
{
   // give room new number
   roomdata.id = roomid;
   roomid++;
   Room room(loggeduser, roomdata);
   room.setState(0);
   std::cout << "Entered create room in manager" << roomid << std::endl;
   // save room in map so handlers find it later
   m_rooms.insert({ room.getIdOfRoom(), room });
   return m_rooms[room.getIdOfRoom()];
}

// func deletes room by id
void RoomManager::deleteRoom(int ID)
{
    // delete room from map, bye
    m_rooms.erase(ID);
}

// func returns state of one room
unsigned int RoomManager::getRoomState(int ID)
{
    // get room copy for state check
    auto mid = m_rooms[ID];
    return mid.getStateOfRoom();
}
// func returns only waiting rooms
std::vector<RoomData> RoomManager::getRooms()
{
    std::vector<RoomData> data_to_return;
    std::cout << "ha?" << std::endl;
    for (auto room : m_rooms)
    {
        std::cout << "heeeeeeee?" << std::endl;

        // only rooms not started show in lobby
        if (room.second.getStateOfRoom() == 0)
        {
            data_to_return.push_back(room.second.getRoomData());
            std::cout << room.second.getRoomData().name << std::endl;
        }
    }
    return data_to_return;
}

// func returns room by id
Room& RoomManager::getRoom(int ID)
{
    // map gives the real room
    return m_rooms[ID];
}

// func changes room state to game started
void RoomManager::startGame(int ID)
{
    // mark room as already in game
    m_rooms[ID].setState(1);
}
