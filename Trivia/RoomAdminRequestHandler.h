#pragma once

#include "IRequestHandler.h"
#include "RoomManager.h"

class RequestHandlerFactory;

class RoomAdminRequestHandler : public IRequestHandler
{

	public:
		RoomAdminRequestHandler(RequestHandlerFactory& req, LoggedUser user, Room room);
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
		RequestResult closeRoomRequest(RequestInfo request);
		RequestResult startGameRequest(RequestInfo request);
		RequestResult getRoomStateRequest(RequestInfo request);
		RequestResult getPlayersInRoomRequest(RequestInfo request);
};
