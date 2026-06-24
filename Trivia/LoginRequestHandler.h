#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"

class LoginRequestHandler : public IRequestHandler
{
public:
	LoginRequestHandler(RequestHandlerFactory& req);
	bool isRequestRelevent(RequestInfo request)override;
	RequestResult handleRequest(RequestInfo request)override;


private:
	RequestHandlerFactory& m_handlerFactory;
	RequestResult login(RequestInfo request);
	RequestResult signup(RequestInfo request);

};
