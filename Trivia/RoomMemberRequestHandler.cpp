#include "RoomMemberRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"


// func saves member user and room data
RoomMemberRequestHandler::RoomMemberRequestHandler(RequestHandlerFactory& req, LoggedUser user, Room room)
    : m_handlerFactory(req), m_user(user), m_room(room), m_roomManager(req.getRoomManager())
{
}   



// func checks member room requests
bool RoomMemberRequestHandler::isRequestRelevent(RequestInfo request)
{
    return request.id == LEAVEROOM || request.id == GETROOMSTATE || request.id == PLAYERSINROOM;
}

// func routes member room request
RequestResult RoomMemberRequestHandler::handleRequest(RequestInfo request)
{
    // member switch, not admin buttons here
    switch (request.id)
    {
        case LEAVEROOM:
			return LeaveRoomRequest(request);
		case GETROOMSTATE:
			return GetRoomStateRequest(request);
        case PLAYERSINROOM:
            return GetPlayersInRoomRequest(request);

    }

    ErrorResponse res;
    res.message = "Error:Not Valid Request";
    RequestResult req;
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    req.newHandler = this;
    return req;
}

// func placeholder for setting member username
void RoomMemberRequestHandler::setUser(std::string user)
{}

// func lets member leave room and return to menu
RequestResult RoomMemberRequestHandler::LeaveRoomRequest(RequestInfo request)
{
	// member leaves, remove name from room
	unsigned int roomId = m_room.getIdOfRoom();
	m_roomManager.getRoom(roomId).removeUser(m_user.getUserName());
    LeaveRoomResponse response;
    response.status = 1;

    MenuRequestHandler* newHandler = m_handlerFactory.createMenuRequestHandler();
    newHandler->setUser(m_user.getUserName());

    RequestResult result;
    // response packet goes to member
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = newHandler;

    return result;
}

// func builds room state response for member
RequestResult RoomMemberRequestHandler::GetRoomStateRequest(RequestInfo request)
{
    // member keeps asking if game started
    unsigned int roomId = m_room.getIdOfRoom();

    Room& room = m_roomManager.getRoom(roomId);
    RoomData data = room.getRoomData();

    GetRoomStateResponse response;
    response.status = 1;
    if (m_roomManager.getRoomState(roomId) == 1)
        response.hasGameBegun = true;
    else
        response.hasGameBegun = false;
    response.players = room.getAllUsers();
    response.numOfQuestionsInGame = data.numOfQuestionsInGame;
    response.timePerQuestion = data.timePerQuestion;

    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;

    return result;
   
}

// func builds players response for member room
RequestResult RoomMemberRequestHandler::GetPlayersInRoomRequest(RequestInfo request)
{
    // send same players list to normal user
    unsigned int roomId = m_room.getIdOfRoom();

    Room& room = m_roomManager.getRoom(roomId);

    GetPlayersInRoomResponse response;
    response.roomId = roomId;
    response.roomadmin = room.getRoomData().roomAdmin;
    response.players = room.getAllUsers();

    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this;

    return result;
}

// func returns member room id
unsigned int RoomMemberRequestHandler::getRoomId()
{
    return m_room.getIdOfRoom();
}

// func returns member username
std::string RoomMemberRequestHandler::getUserName()
{
    return m_user.getUserName();
}
