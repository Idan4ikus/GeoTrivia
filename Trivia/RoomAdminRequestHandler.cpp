#include "RoomAdminRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "GameManager.h"
#include "GameRequestHandler.h"
#include "MenuRequestHandler.h"


// func saves admin user and room data
RoomAdminRequestHandler::RoomAdminRequestHandler(RequestHandlerFactory& req, LoggedUser user, Room room)
    : m_handlerFactory(req), m_user(user), m_room(room), m_roomManager(req.getRoomManager())
{
}

// func checks admin room requests
bool RoomAdminRequestHandler::isRequestRelevent(RequestInfo request)
{
    if (request.id == STARTGAME || request.id == CLOSEROOM || request.id == GETROOMSTATE || request.id == PLAYERSINROOM)
        return true;
    return false;
}

// func routes admin room request
RequestResult RoomAdminRequestHandler::handleRequest(RequestInfo request)
{
    // big admin switch, buttons come here
    switch (request.id)
    {
    case STARTGAME:
        return startGameRequest(request);
    case CLOSEROOM:
        return closeRoomRequest(request);
    case GETROOMSTATE:
        return getRoomStateRequest(request);
    case PLAYERSINROOM:
        return getPlayersInRoomRequest(request);
    }

    ErrorResponse res;
    res.message = "Error:Not Valid Request";
    RequestResult req;
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    req.newHandler = this;
    return req;
}

// func closes the room and returns admin to menu
RequestResult RoomAdminRequestHandler::closeRoomRequest(RequestInfo request)
{
    // admin says room bye bye
    unsigned int roomId = m_room.getIdOfRoom();

    // remove it from manager map
    m_roomManager.deleteRoom(roomId);

    CloseRoomResponse response;
    response.status = 1;

    MenuRequestHandler* newHandler = m_handlerFactory.createMenuRequestHandler();
    newHandler->setUser(m_user.getUserName());

    RequestResult result;
    // response packet goes to admin
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = newHandler;

    return result;
}

// func starts game for the room
RequestResult RoomAdminRequestHandler::startGameRequest(RequestInfo request)
{
    // admin pressed start, so room becomes game
    unsigned int roomId = m_room.getIdOfRoom();

    m_roomManager.startGame(roomId);
    // game object gets made from room players
    m_handlerFactory.getGameManager().createGame(m_roomManager.getRoom(roomId));

    StartGameResponse response;
    response.status = 1;

    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = m_handlerFactory.createGameRequestHandler(m_user);

    return result;
}

// func builds room state response for admin
RequestResult RoomAdminRequestHandler::getRoomStateRequest(RequestInfo request)
{
    // room id from handler, not from json
    unsigned int roomId = m_room.getIdOfRoom();

    Room& room = m_roomManager.getRoom(roomId);
    RoomData data = room.getRoomData();

    GetRoomStateResponse response;
    response.status = 1;
    if(m_roomManager.getRoomState(roomId) == 1)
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

// func builds players response for admin room
RequestResult RoomAdminRequestHandler::getPlayersInRoomRequest(RequestInfo request)
{
    // admin also needs to see users list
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

// func returns admin room id
unsigned int RoomAdminRequestHandler::getRoomId()
{
    return m_room.getIdOfRoom();
}

// func returns admin username
std::string RoomAdminRequestHandler::getUserName()
{
    return m_user.getUserName();
}
