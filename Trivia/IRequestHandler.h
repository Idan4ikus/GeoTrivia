#pragma once
#include "IncludeMaster.h"


class IRequestHandler;

struct RequestInfo
{
	byte id;
	time_t reciveTime;
	std::vector<byte> buffer;
};

struct RequestResult
{
	std::vector<byte> response;
	IRequestHandler* newHandler;
};

enum Codes {
	LOGIN = 1,
	SIGNUP = 2,
	ERRORREP = 50
};

enum MenuCodes {
	LOGOUT = 3,
	STATS = 4,
	HIGH = 5,
	ROOM = 6,
	CREATEROOM = 7,
	JOINROOM = 8,
	PLAYERSINROOM = 9,
	STARTGAME = 10,
	LEAVEROOM = 11,
	GETROOMSTATE = 12,
	CLOSEROOM = 13,
	LEAVEGAME = 14,
	GETQUESTION = 15,
	SUBMITANSWER = 16,
	GETGAMERESULTS = 17
};

class IRequestHandler
{
public:
	virtual ~IRequestHandler() = default;
	virtual bool isRequestRelevent(RequestInfo request)=0;
	virtual RequestResult handleRequest(RequestInfo request) = 0;
};

#ifndef IREQUESTHANDLER
#define IREQUESTHANDLER

#endif
