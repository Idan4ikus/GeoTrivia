#pragma once
#include "IncludeMaster.h"
#include "IDataBase.h"
#include "Game.h"


class GameManager
{
public:
	GameManager(IDataBase* data);
	Game& createGame(Room room);
	Question getQuestionForUser(std::string user);
	SubmitAnswerResponse submitAnswer(std::string user, unsigned int answerId);
	GetGameResultsResponse getGameResults(std::string user);
	LeaveGameResponse leaveGame(std::string user);
private:
	IDataBase* m_database;
	std::vector<Game> m_games;
	std::map<std::string, int> m_userGames;
};
