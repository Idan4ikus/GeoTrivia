#pragma once
#include "IRequestHandler.h"
#include "GameManager.h"

class RequestHandlerFactory;

class GameRequestHandler : public IRequestHandler
{
public:
	GameRequestHandler(RequestHandlerFactory& req, LoggedUser user);
	bool isRequestRelevent(RequestInfo request)override;
	RequestResult handleRequest(RequestInfo request)override;
	std::string getUserName();
private:
	LoggedUser m_user;
	GameManager& m_gameManager;
	RequestHandlerFactory& m_handlerFactory;
	RequestResult getQuestion(RequestInfo request);
	RequestResult submitAnswer(RequestInfo request);
	RequestResult getGameResults(RequestInfo request);
	RequestResult leaveGame(RequestInfo request);
};
