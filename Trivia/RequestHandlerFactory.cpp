#include "RequestHandlerFactory.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "StatisticsManager.h"
#include "GameManager.h"
#include "GameRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"


// func creates managers used by all handlers
RequestHandlerFactory::RequestHandlerFactory(IDataBase* data):m_database(data)
{
    // make all manager boxes
    m_loginManager = new LoginManager(data);
    m_statisticsManager = new StatisticManager(data);
    m_RoomManager = new RoomManager();
    m_gameManager = new GameManager(data);
}

// func creates handler for not logged users
LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
    // new login handler thing
    LoginRequestHandler* req = new LoginRequestHandler(*this);
    return req;
}

// func creates handler for menu users
MenuRequestHandler* RequestHandlerFactory::createMenuRequestHandler()
{
    // new menu handler thing
    MenuRequestHandler* req = new MenuRequestHandler(*this);
    return req;
}

// func returns the room manager
RoomManager& RequestHandlerFactory::getRoomManager()
{
    // same room manager for everyone
    return *m_RoomManager;
}

// func returns the statistics manager
StatisticManager& RequestHandlerFactory::getStatisticsManager()
{
    return *m_statisticsManager;
}

// func creates handler for room admin
RoomAdminRequestHandler* RequestHandlerFactory::createRoomAdminRequestHandler(LoggedUser user, Room room)
{
    // admin handler gets room copy
    RoomAdminRequestHandler* req = new RoomAdminRequestHandler(*this,user,room);
    return req;
}

// func creates handler for room member
RoomMemberRequestHandler* RequestHandlerFactory::createRoomMemberRequestHandler(LoggedUser user, Room room)
{
    RoomMemberRequestHandler* req = new RoomMemberRequestHandler(*this, user, room);
    return req;
}

// func returns the login manager
LoginManager& RequestHandlerFactory::getLoginManager()
{
    return *m_loginManager;
}

// func creates handler for active game
GameRequestHandler* RequestHandlerFactory::createGameRequestHandler(LoggedUser user)
{
    // game handler for this user
    GameRequestHandler* req = new GameRequestHandler(*this, user);
    return req;
}

// func returns the game manager
GameManager& RequestHandlerFactory::getGameManager()
{
    return *m_gameManager;
}
