#pragma once
#include <list>

#include "IncludeMaster.h"


class IDataBase
{
public:
	virtual ~IDataBase() = default;
	virtual int doesUserExit(std::string username) = 0;
	virtual int doesPasswordMatch(std::string username,std::string password) = 0;
	virtual int AddNewUser(std::map<std::string, std::string> TheParameters) = 0;
	
	virtual std::list<Question> getQuestions(int) =0;
	virtual double getPlayerAverageAnswerTime(std::string username) =0;
	virtual int getNumOfCorrectAnswers(std::string username)=0;
	virtual int getNumOfWrongAnswers(std::string username) = 0;
	virtual int getNumOfTotalAnswers(std::string username)=0;
	virtual int getNumOfPlayerGames(std::string username)=0;
	virtual int getPlayerScore(std::string username)=0;
	virtual std::vector <std::pair<std::string, int>>getHighestScores()=0;
	virtual void increaseTheRooms(std::string username) = 0;
	virtual void addAnswerToStats(std::string username, int questionId, int answerTime, int correct, int score) = 0;

};
