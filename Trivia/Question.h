#pragma once
#include "IncludeMaster.h"


class Question {
public:
	Question() = default;
	Question(std::string question,std::vector<std::string> possibleAnswers,int correctAnswer, int id = 0);
	std::string getQuestion();
	std::vector<std::string> getPossibleAnswers();
	int getCorrectAnswerId();
	int getQuestionId();
private:
	int m_id;
	int m_correctAnswer;
	std::string m_question;
	std::vector<std::string> m_possibleAnswers;
};
