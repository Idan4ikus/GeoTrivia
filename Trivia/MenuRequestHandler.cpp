#include "MenuRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "StatisticsManager.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"


// func keeps factory for menu requests
MenuRequestHandler::MenuRequestHandler(RequestHandlerFactory& req) : m_handlerFactory(req)
{

}

// func checks if menu can handle this request
bool MenuRequestHandler::isRequestRelevent(RequestInfo request)
{
	if (request.id == LOGOUT || request.id == STATS || request.id == HIGH || request.id == ROOM || request.id == CREATEROOM || request.id == JOINROOM || request.id == PLAYERSINROOM)
        return true;
    return false;
}

// func routes menu request by request id
RequestResult MenuRequestHandler::handleRequest(RequestInfo request)
{
	// big menu router, all lobby stuff comes here
	switch (request.id)
    {
        case LOGOUT:
            return logOutRequest(request);
        case STATS:
            return getPersonalStatsRequest(request);
        case HIGH:
            return getHighScoresRequest(request);
        case ROOM:
            return getRoomsRequest(request);
        case CREATEROOM:
            return createRoomRequest(request);
        case JOINROOM:
            return joinRoomRequest(request);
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





// func saves username in menu handler
void MenuRequestHandler::setUser(std::string user)
{
    m_user = user;
}





// func handles logout request
RequestResult MenuRequestHandler::logOutRequest(RequestInfo request)
{
    return RequestResult();

}

// func gets waiting rooms for the GUI
RequestResult MenuRequestHandler::getRoomsRequest(RequestInfo request)
{
    // room manager has the room map
    RoomManager& manager = m_handlerFactory.getRoomManager();
    std::cout << "Before get" << std::endl;
    // get lobby rooms
    std::vector<RoomData> rooms = manager.getRooms();
    std::cout << "After get" << std::endl;
    for (auto room : rooms)
    {
        std::cout << room.name << std::endl;
    }
    RequestResult req;
    GetRoomsResponse res;
    res.status = 1;
    res.rooms = rooms;

    std::cout << "Before sel" << std::endl;
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    std::cout << "After el" << std::endl;

    req.newHandler = this;
    return req;
}

// func gets players inside one room
RequestResult MenuRequestHandler::getPlayersInRoomRequest(RequestInfo request)
{
    RoomManager& manager = m_handlerFactory.getRoomManager();
    // room id comes from client json
    GetPlayersInRoomRequest room = JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(request.buffer);
    std::string admin = manager.getRoom(room.roomId).getRoomData().roomAdmin;
    std::vector<std::string> players = manager.getRoom(room.roomId).getAllUsers();
    RequestResult req;
    GetPlayersInRoomResponse res;
    res.players = players;
    res.roomadmin = admin;
    res.roomId = room.roomId;
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    req.newHandler = this;
    return req;
}

// func gets personal stats for one user
RequestResult MenuRequestHandler::getPersonalStatsRequest(RequestInfo request)
{
    // stats manager asks db
    StatisticManager stats = m_handlerFactory.getStatisticsManager();
    PersonalStatsRequest user = JsonRequestPacketDeserializer::deserializePersonalStatsRequest(request.buffer);
    std::vector<double> personalstats = stats.getUserStatistics(user.username);
    if (personalstats.empty())
        throw MyException("Error:Problem With UserStats");
    RequestResult req;
    GetPersonalStatsResponse res;
    res.status = 1;
    res.statistics = personalstats;
    res.username = user.username;
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    std::cout << "Passed the serializer part" << std::endl;
    req.newHandler = this;
    return req;
}

// func gets highest scores table
RequestResult MenuRequestHandler::getHighScoresRequest(RequestInfo request)
{
    StatisticManager stats = m_handlerFactory.getStatisticsManager();
    std::vector<std::pair<std::string, int>> scores = stats.getHighestScores();
    if (scores.empty())
        throw MyException("Error:Problem With Highest Scores");
    RequestResult req;
    GetHighScoreResponse res;
    res.status = 1;
    res.scores = scores;
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    req.newHandler = this;
    return req;
}

// func joins current user to a room
RequestResult MenuRequestHandler::joinRoomRequest(RequestInfo request)
{
    RoomManager& manager = m_handlerFactory.getRoomManager();
    JoinRoomRequest join = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(request.buffer);
    // find room before adding user
    Room& room = manager.getRoom(join.roomId);
    room.addUser(m_user); 
    RequestResult req;
    JoinRoomResponse res;
    res.status = 1;
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    req.newHandler = m_handlerFactory.createRoomMemberRequestHandler(LoggedUser(m_user), room);
    return req;
}

// func creates a new room and makes user admin
RequestResult MenuRequestHandler::createRoomRequest(RequestInfo request)
{
    RoomManager& manager = m_handlerFactory.getRoomManager();
    // create room values from gui
    CreateRoomRequest create = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(request.buffer);
    RoomData data;
    data.id = 0;
    data.name = create.roomName;
    data.roomAdmin = create.roomAdmin;
    data.maxPlayers = create.maxUsers;
    data.numOfQuestionsInGame = create.numOfQuestionsInGame;
    data.timePerQuestion = create.timePerQuestion;
    data.status = 1;
    data.roomAdmin = m_user;
    Room& room = manager.createRoom(m_user, data);
    RequestResult req;
    CreateRoomResponse res;
    res.status = 1;
    res.roomId = room.getIdOfRoom();
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    req.newHandler = m_handlerFactory.createRoomAdminRequestHandler(LoggedUser(m_user), room);
    return req;
}
