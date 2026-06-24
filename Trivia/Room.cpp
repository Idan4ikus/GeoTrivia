#include "Room.h"
#include "LoggedUser.h"
#include <algorithm>


// func creates room and adds the admin user
Room::Room(std::string usr, RoomData data):m_roomData(data)
{
    // admin is first player in room
    addUser(usr);
}

// func adds user to room players
void Room::addUser(std::string loggeduser)
{
    // shove player into room list
    m_users.push_back(loggeduser);
}

// func returns room id
int Room::getIdOfRoom()  
{  
   return static_cast<int>(m_roomData.id);
}
// func returns room state
unsigned int Room::getStateOfRoom()
{
    return m_roomData.status;
}
// func removes user from room players
void Room::removeUser(std::string loggeduser)
{
    // find player before erase so it dont crash
    auto it = std::find(m_users.begin(), m_users.end(), loggeduser);
    if (it != m_users.end()) {
        m_users.erase(it);
    }
}

// func returns room data
RoomData Room::getRoomData()
{
    return this->m_roomData;
}

// func returns all users inside room
std::vector<std::string> Room::getAllUsers()
{
    // return copy of names
    return m_users;
}

// func changes room state
void Room::setState(unsigned int state)
{
    // 0 waiting, 1 game started
    m_roomData.status = state;
}
