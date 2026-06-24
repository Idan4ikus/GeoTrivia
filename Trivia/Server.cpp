#include "Server.h"
#include <cstdlib>
#include "SqliteDataBase.h"

// func creates database, factory, and communicator
Server::Server():m_database(new SqliteDataBase()), m_handlerfactiry(m_database), m_communicator(m_handlerfactiry)
{
}

// func destroys server object
Server::~Server()
{

}

// func starts exit thread and server communicator
void Server::run()
{
	// side thread just watches console exit word
	std::thread fread(&Server::WaitForExit, this);
	fread.detach();
	// real server starts listening here
	// blocking listen loop starts here
	m_communicator.startHandleRequests();

}

// func waits until console gets EXIT
void Server::WaitForExit()
{
	std::string exit;
	while (exit != "EXIT")
	{
		// type EXIT and server dies
		std::cin >> exit;
	}
	std::exit(EXIT_FAILURE);
}
