#include "Question.h"


// func creates question object with answers and id
Question::Question(std::string question, std::vector<std::string> possibleAnswers,int correctAnswer, int id):m_question(question)
	,m_possibleAnswers(possibleAnswers),m_correctAnswer(correctAnswer), m_id(id)
{
	// all values already went in by initializer list
}

// func returns question text
std::string Question::getQuestion()
{
	// question text only
	return this->m_question;
}

// func returns possible answers
std::vector<std::string> Question::getPossibleAnswers()
{
	// four answers go back
	return this->m_possibleAnswers;
}

// func returns correct answer id
int Question::getCorrectAnswerId()
{
	// id is what client sends back
	return this->m_correctAnswer;
}

// func returns database question id
int Question::getQuestionId()
{
	return this->m_id;
}
