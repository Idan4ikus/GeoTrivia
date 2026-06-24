#pragma once
#include "IDataBase.h"
#include "IncludeMaster.h"



class SqliteDataBase :public  IDataBase
{
public:
	SqliteDataBase();
	int doesUserExit(std::string username) override;
	int doesPasswordMatch(std::string username, std::string password) override;
	int AddNewUser(std::map<std::string, std::string> TheParameters) override;
	std::list<Question> getQuestions(int) override;
	double getPlayerAverageAnswerTime(std::string username) override;
	int getNumOfCorrectAnswers(std::string username)override;
	int getNumOfWrongAnswers(std::string username) override;
	int getNumOfTotalAnswers(std::string username)override;
	int getNumOfPlayerGames(std::string username)override;
	int getPlayerScore(std::string username)override;

	static int CallBackScores(void* data, int argc, char** argv, char** azColName);
	std::vector <std::pair<std::string, int> >getHighestScores() override;

	void increaseTheRooms(std::string username) override;
	void addAnswerToStats(std::string username, int questionId, int answerTime, int correct, int score) override;
	static std::string CreateTheSheilta(std::string Table_Name, std::map<std::string, std::string> TheParameters);
	static int AddToTable(std::string The_Sheilta);

};
