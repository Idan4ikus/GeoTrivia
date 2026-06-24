#pragma once
#include "IRequestHandler.h"
#include "RoomManager.h"

class RequestHandlerFactory;

class RoomMemberRequestHandler : public IRequestHandler
{
	public:
	RoomMemberRequestHandler(RequestHandlerFactory& req, LoggedUser user, Room room);
	bool isRequestRelevent(RequestInfo request)override;
	RequestResult handleRequest(RequestInfo request)override;
	void setUser(std::string user);
	unsigned int getRoomId();
	std::string getUserName();
private:
	Room m_room;
	LoggedUser m_user;
	RoomManager& m_roomManager;
	RequestHandlerFactory& m_handlerFactory;
	RequestResult LeaveRoomRequest(RequestInfo request);
	RequestResult GetRoomStateRequest(RequestInfo request);
	RequestResult GetPlayersInRoomRequest(RequestInfo request);
};
