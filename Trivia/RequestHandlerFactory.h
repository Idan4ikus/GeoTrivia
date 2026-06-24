#pragma once
#include "LoginManager.h"
#include "IDataBase.h"
#include "IncludeMaster.h"
#include "RoomManager.h"
#include"StatisticsManager.h"

class LoginRequestHandler;
class MenuRequestHandler;
class RoomAdminRequestHandler;
class RoomMemberRequestHandler;
class GameRequestHandler;
class GameManager;

class RequestHandlerFactory
{
public:
	RequestHandlerFactory(IDataBase* data);
	LoginRequestHandler* createLoginRequestHandler();
	LoginManager& getLoginManager();
	MenuRequestHandler* createMenuRequestHandler();
	RoomManager& getRoomManager();
	StatisticManager& getStatisticsManager();

	RoomAdminRequestHandler* createRoomAdminRequestHandler(LoggedUser user, Room room);
	RoomMemberRequestHandler* createRoomMemberRequestHandler(LoggedUser user, Room room);
	GameRequestHandler* createGameRequestHandler(LoggedUser user);
	GameManager& getGameManager();
private:

	IDataBase* m_database;
	LoginManager* m_loginManager;
	RoomManager* m_RoomManager;
	StatisticManager* m_statisticsManager;
	GameManager* m_gameManager;

};
