#pragma once
#pragma once
#include "IRequestHandler.h"

class RequestHandlerFactory;

class MenuRequestHandler : public IRequestHandler
{
public:
	MenuRequestHandler(RequestHandlerFactory& req);
	bool isRequestRelevent(RequestInfo request)override;
	RequestResult handleRequest(RequestInfo request)override;
	void setUser(std::string user);
private:
	RequestHandlerFactory& m_handlerFactory;
	std::string m_user;

	RequestResult logOutRequest(RequestInfo request);
	RequestResult getRoomsRequest(RequestInfo request);
	RequestResult getPlayersInRoomRequest(RequestInfo request);
	RequestResult getPersonalStatsRequest(RequestInfo request);
	RequestResult getHighScoresRequest(RequestInfo request);
	RequestResult joinRoomRequest(RequestInfo request);
	RequestResult createRoomRequest(RequestInfo request);
};
