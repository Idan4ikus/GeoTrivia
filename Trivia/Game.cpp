#include "Game.h"
#include <algorithm>
#include <ctime>
#include <random>


// func builds a new game with questions and players
Game::Game(std::vector<Question> questions, std::vector<std::string> players)
{
	// copy questions into this game
	m_questions = questions;
	std::random_device randomDevice;
	std::mt19937 rng(randomDevice());
	int i = 0;
	// make game data for every player
	while (i < players.size())
	{
		GameData data;
		data.correctAnswerCount = 0;
		data.wrongAnswerCount = 0;
		data.averageAnswerTime = 0;
		data.questionIndex = 0;
		data.isLeft = 0;
		data.questionStartTime = 0;
		data.questions = m_questions;
		if (data.questions.size() > 1)
		{
			// same questions, but this player gets his own order
			std::shuffle(data.questions.begin(), data.questions.end(), rng);
			std::rotate(data.questions.begin(), data.questions.begin() + (i % data.questions.size()), data.questions.end());
		}
		if (!data.questions.empty())
			data.currentQuestion = data.questions[0];
		m_players.insert({ players[i], data });
		i++;
	}
}

// func gives the next question to the player
Question Game::getQuestionForUser(std::string user)
{
	// grab this player progress thing
	GameData& data = m_players[user];
	if (data.questionIndex >= data.questions.size())
		// no question, throw and handler will deal
		throw MyException("Error:No More Questions");
	data.currentQuestion = data.questions[data.questionIndex];
	// timer starts when question is sent to player
	data.questionStartTime = std::time(nullptr);
	return data.currentQuestion;
}

// func returns the current question without moving forward
Question Game::getCurrentQuestionForUser(std::string user)
{
	// grab this player progress thing
	GameData& data = m_players[user];
	if (data.questionIndex >= data.questions.size())
		throw MyException("Error:No More Questions");
	return data.questions[data.questionIndex];
}

// func calculates how long the player took
unsigned int Game::getAnswerTimeForUser(std::string user)
{
	// grab this player progress thing
	GameData& data = m_players[user];
	if (data.questionStartTime == 0)
	{
		return 0;
	}

	time_t now = std::time(nullptr);
	double diff = std::difftime(now, data.questionStartTime);
	if (diff < 0)
	{
		return 0;
	}

	return static_cast<unsigned int>(diff);
}

// func checks the answer and updates player progress
SubmitAnswerResponse Game::submitAnswer(std::string user, unsigned int answerId)
{
	SubmitAnswerResponse response;
	response.status = 0;
	response.correctAnswerId = 0;

	// grab this player progress thing
	GameData& data = m_players[user];
	if (data.questionIndex >= data.questions.size())
	{
		return response;
	}

	// current question decides correct answer
	Question question = data.questions[data.questionIndex];
	response.correctAnswerId = question.getCorrectAnswerId();
	response.status = 1;
	unsigned int answerTime = getAnswerTimeForUser(user);

	if (answerId == response.correctAnswerId)
		data.correctAnswerCount++;
	else
		data.wrongAnswerCount++;

	unsigned int totalAnswers = data.correctAnswerCount + data.wrongAnswerCount;
	if (totalAnswers > 0)
	{
		// lazy average math thing
		data.averageAnswerTime = ((data.averageAnswerTime * (totalAnswers - 1)) + answerTime) / totalAnswers;
	}

	data.questionIndex++;
	if (data.questionIndex < data.questions.size())
	{
		// next question waits until GUI asks for it
		data.currentQuestion = data.questions[data.questionIndex];
		data.questionStartTime = 0;
	}

	return response;
}

// func marks the player as left
void Game::removePlayer(std::string user)
{
	m_players[user].isLeft = 1;
}

// func builds the final player results
std::vector<PlayerResults> Game::getGameResults()
{
	std::vector<PlayerResults> results;

	// walk all players and make results
	for (auto player : m_players)
	{
		PlayerResults result;
		result.username = player.first;
		result.correctAnswerCount = player.second.correctAnswerCount;
		result.wrongAnswerCount = player.second.wrongAnswerCount;
		result.averageAnswerTime = player.second.averageAnswerTime;
		results.push_back(result);
	}

	return results;
}

// func checks if all active players finished
bool Game::isGameFinished()
{
	// walk all players and make results
	for (auto player : m_players)
	{
		if (player.second.isLeft == 0 && player.second.questionIndex < player.second.questions.size())
			return false;

	}
	return true;
}
