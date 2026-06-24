#pragma once
#include"Communicator.h"
#include "IDataBase.h"
#include "RequestHandlerFactory.h"

class Server
{
public:
	Server();
	~Server();
	void run();
	void WaitForExit();
private:
	IDataBase* m_database;
	RequestHandlerFactory m_handlerfactiry;
	Communicator m_communicator;
};
