#pragma once
#include "IncludeMaster.h"
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"

#define port 6767



class Communicator
{
public:
	Communicator(RequestHandlerFactory& req);
	~Communicator();
	void handleNewClient(SOCKET sc);
	void bindAndListen();
	void startHandleRequests();
	void Closesocket(SOCKET sc);
	int getHandlerRoomId(IRequestHandler* handler);
	std::string getHandlerUserName(IRequestHandler* handler);
private:
	void sendRoomsUpdateToAllClients();
	void sendPlayersUpdateToRoom(unsigned int roomId);
	void clientHandler(SOCKET sc);
	void After(SOCKET sc);
	std::map<SOCKET, IRequestHandler*> m_clients;
	std::map<SOCKET, unsigned int> m_clientRoom;
	SOCKET _serverSocket;
	RequestHandlerFactory& m_handlerfactory;
};

