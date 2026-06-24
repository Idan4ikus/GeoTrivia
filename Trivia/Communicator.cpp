#include "Communicator.h"
#include "Helper.h"
#include "JsonResponsePacketSerializer.h"
#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "GameRequestHandler.h"

std::condition_variable cv;
using namespace std;
int roomid = 0;

// func creates the server socket and keeps the handler factory
Communicator::Communicator(RequestHandlerFactory& req) : m_handlerfactory(req)
{

	// this server use TCP. that why SOCK_STREAM & IPPROTO_TCP
	// if the server use UDP we will use: SOCK_DGRAM & IPPROTO_UDP
	_serverSocket = socket(AF_INET,  SOCK_STREAM,  IPPROTO_TCP); 

	if (_serverSocket == INVALID_SOCKET)
		throw std::exception(__FUNCTION__ " - socket");
}

// func closes the main server socket
Communicator::~Communicator()
{
	try
	{
		// the only use of the destructor should be for freeing 
		// resources that was allocated in the constructor
		closesocket(_serverSocket);
	}
	catch (...) {}

}

// func binds the socket to the port and starts listening
void Communicator::bindAndListen()
{
	struct sockaddr_in sa = { 0 };
	
	sa.sin_port = htons(port); // port that server will listen for
	sa.sin_family = AF_INET;   // must be AF_INET
	sa.sin_addr.s_addr = INADDR_ANY;    // when there are few ip's for the machine. We will use always "INADDR_ANY"

	// Connects between the socket and the configuration (port and etc..)
	if (bind(_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - bind");
	
	// Start listening for incoming requests of clients
	if (listen(_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - listen");
	std::cout << "Listening on port " << port << std::endl;
	 


}


// func accepts new clients and starts a thread for each one
void Communicator::startHandleRequests()
{

	// this accepts the client and create a specific socket from server to this client
	// the process will not continue until a client connects to the server

	bindAndListen();
	std::cout << "Waiting for client connection request" << std::endl;
	std::string exit;

	// accept clients forever basically
	while (true)
	{



		SOCKET client_socket = accept(_serverSocket, NULL, NULL);
		if (client_socket == INVALID_SOCKET)
			throw std::exception(__FUNCTION__);

		std::cout << "Client accepted. Server and client can speak" << std::endl;
		
		m_clients.insert({ client_socket, m_handlerfactory.createLoginRequestHandler()});
		std::thread fread1(&Communicator::handleNewClient, this, client_socket);
		fread1.detach();
	}
	// the function that handle the conversation with the client
	//fread1.detach();
}
// func closes one client socket
void Communicator::Closesocket(SOCKET sc)
{
	closesocket(sc);
}

// func reads client packets and sends the right response back
void Communicator::handleNewClient(SOCKET sc)
{
	while (true)
	{
		try
		{
			auto now = std::chrono::system_clock::now();

			unsigned int type = 0;
			int length = 0;
			std::vector<byte> json;

			// read the custom packet: code, length, and json body
			Helper::GetBinData(sc, type, length, json);

			// type 0 means the client closed the connection
			if (type == 0)//length <= 0 || json.empty()
			{
				break;
			}
			if (!json.empty())
			{
				std::string jsonText(json.begin(), json.end());
				std::cout << "Json: " << jsonText << std::endl;
			}

			// request packet after helper reads it
			RequestInfo request;
			request.id = type;
			request.reciveTime = std::chrono::system_clock::to_time_t(now);
			request.buffer = json;

			// close request also stops this client loop
			if (type == 0)
			{
				std::cout << "zashol" << std::endl;
				Closesocket(sc);
				break;
			}

			IRequestHandler* req = m_clients[sc];

			// current handler knows what this client is allowed to do now
			RequestResult res = req->handleRequest(request);

			// room list and players list are sent to more than one client
			if (request.id == ROOM || request.id == PLAYERSINROOM)
			{
				for (auto usr : m_clients)
				{
					if (usr.second)
						Helper::SendBinData(usr.first, res.response);
				}
			}


			else if (request.id == CREATEROOM || request.id == JOINROOM)
			{
				// after create or join, remember which room this socket belongs to
				int roomId = getHandlerRoomId(res.newHandler);

				if (roomId != -1)
				{
					m_clientRoom[sc] = roomId;
				}
				Helper::SendBinData(sc, res.response);

				if (request.id == CREATEROOM)
				{
					// new room should appear on all room screens
					sendRoomsUpdateToAllClients();
				}
				else if (request.id == JOINROOM && roomId != -1)
				{
					// new player should appear only inside this room
					sendPlayersUpdateToRoom(roomId);
				}
			}

			else if (request.id == STARTGAME)
			{
				// when admin starts game, every player in that room moves to game handler
				unsigned int roomId = m_clientRoom[sc];

				// tell all lobby clients rooms changed
				for (auto& client : m_clients)
				{
					auto room = m_clientRoom.find(client.first);
					if (room != m_clientRoom.end() && room->second == roomId)
					{
						std::string username = getHandlerUserName(client.second);
						if (username != "")
						{
							m_clients[client.first] = m_handlerfactory.createGameRequestHandler(LoggedUser(username));
						}
						Helper::SendBinData(client.first, res.response);
					}
				}

				sendRoomsUpdateToAllClients();
				continue;
			}

			else if (request.id == CLOSEROOM)
			{
				// closing a room moves all room users back to menu handler
				unsigned int roomId = m_clientRoom[sc];

				// tell all lobby clients rooms changed
				for (auto& client : m_clients)
				{
					auto room = m_clientRoom.find(client.first);
					if (room != m_clientRoom.end() && room->second == roomId)
					{
						Helper::SendBinData(client.first, res.response);
						std::string username = getHandlerUserName(client.second);
						if (username != "")
						{
							MenuRequestHandler* menuHandler = m_handlerfactory.createMenuRequestHandler();
							menuHandler->setUser(username);
							m_clients[client.first] = menuHandler;
						}
						m_clientRoom.erase(client.first);
					}
				}

				sendRoomsUpdateToAllClients();
				continue;
			}

			else if (request.id == LEAVEROOM)
			{
				// leaving room removes only this socket from the room map
				unsigned int roomId = m_clientRoom[sc];

				Helper::SendBinData(sc, res.response);

				if (res.newHandler != nullptr)
				{
					m_clients[sc] = res.newHandler;
				}

				m_clientRoom.erase(sc);
				sendPlayersUpdateToRoom(roomId);
				continue;
			}
			else
				Helper::SendBinData(sc, res.response);

			if (res.newHandler != nullptr)
			{
				m_clients[sc] = res.newHandler;
			}

			std::cout << "Here" << std::endl;
		}

		catch (const std::exception& e)
		{
			// send errors as normal server packets so the GUI can show them
			RequestResult req;
			ErrorResponse res;
			res.message = e.what();
			req.response = JsonResponsePacketSerializer::serializeResponse(res);
			req.newHandler = nullptr;
			Helper::SendBinData(sc, req.response);
			std::cout << e.what() << std::endl;
		}
	}

	m_clients.erase(sc);
	m_clientRoom.erase(sc);
	Closesocket(sc);
}

// func sends the current waiting-room list to all clients
void Communicator::sendRoomsUpdateToAllClients()
{
	GetRoomsResponse response;
	response.status = 1;
	response.rooms = m_handlerfactory.getRoomManager().getRooms();

	std::vector<byte> buffer = JsonResponsePacketSerializer::serializeResponse(response);

	for (auto& client : m_clients)
	{
		if (client.second)
		{
			Helper::SendBinData(client.first, buffer);
		}
	}
}

// func sends the player list only to clients inside one room
void Communicator::sendPlayersUpdateToRoom(unsigned int roomId)
{
	Room& room = m_handlerfactory.getRoomManager().getRoom(roomId);

	GetPlayersInRoomResponse response;
	response.roomId = roomId;
	response.roomadmin = room.getRoomData().roomAdmin;
	response.players = room.getAllUsers();

	std::vector<byte> buffer = JsonResponsePacketSerializer::serializeResponse(response);

	for (auto& client : m_clients)
	{
		auto clientRoom = m_clientRoom.find(client.first);
		if (clientRoom != m_clientRoom.end() && clientRoom->second == roomId)
		{
			Helper::SendBinData(client.first, buffer);
		}
	}
}

// func checks if a handler is connected to a room and returns that room id
int Communicator::getHandlerRoomId(IRequestHandler* handler)
{
	RoomAdminRequestHandler* admin = dynamic_cast<RoomAdminRequestHandler*>(handler);

	if (admin != nullptr)
	{
		return admin->getRoomId();
	}

	RoomMemberRequestHandler* member = dynamic_cast<RoomMemberRequestHandler*>(handler);

	if (member != nullptr)
	{
		return member->getRoomId();
	}

	return -1;
}

// func gets the username from the current handler type
std::string Communicator::getHandlerUserName(IRequestHandler* handler)
{
	RoomAdminRequestHandler* admin = dynamic_cast<RoomAdminRequestHandler*>(handler);

	if (admin != nullptr)
	{
		return admin->getUserName();
	}

	RoomMemberRequestHandler* member = dynamic_cast<RoomMemberRequestHandler*>(handler);

	if (member != nullptr)
	{
		return member->getUserName();
	}

	GameRequestHandler* game = dynamic_cast<GameRequestHandler*>(handler);

	if (game != nullptr)
	{
		return game->getUserName();
	}

	return "";
}
