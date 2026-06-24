#pragma once
#include "IncludeMaster.h"


struct GameData
{
	Question currentQuestion;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	unsigned int averageAnswerTime;
	unsigned int questionIndex;
	unsigned int isLeft;
	time_t questionStartTime;
	std::vector<Question> questions;
};

class Game
{
public:
	Game() = default;
	Game(std::vector<Question> questions, std::vector<std::string> players);
	Question getQuestionForUser(std::string user);
	Question getCurrentQuestionForUser(std::string user);
	unsigned int getAnswerTimeForUser(std::string user);
	SubmitAnswerResponse submitAnswer(std::string user, unsigned int answerId);
	void removePlayer(std::string user);
	std::vector<PlayerResults> getGameResults();
	bool isGameFinished();
private:
	std::vector<Question> m_questions;
	std::map<std::string, GameData> m_players;
};
