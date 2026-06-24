#include "GameManager.h"


// func keeps the database pointer for game manager
GameManager::GameManager(IDataBase* data) : m_database(data)
{
}

// func creates a game from a room
Game& GameManager::createGame(Room room)
{
	// take room settings for game
	// room settings go into game
	RoomData data = room.getRoomData();
	// db gives questions as list
	std::list<Question> questionList = m_database->getQuestions(data.numOfQuestionsInGame);
	std::vector<Question> questions;

	// copy db list into vector
	for (auto question : questionList)
	{
		questions.push_back(question);
	}

	// build game with players from room
	Game game(questions, room.getAllUsers());
	m_games.push_back(game);

	// last game is the one we just pushed
	int gameIndex = static_cast<int>(m_games.size()) - 1;
	std::vector<std::string> players = room.getAllUsers();
	int i = 0;
	while (i < players.size())
	{
		m_userGames[players[i]] = gameIndex;
		// for every player count this game in statistics
		m_database->increaseTheRooms(players[i]);
		i++;
	}

	return m_games[gameIndex];
}

// func gets the next question for a user
Question GameManager::getQuestionForUser(std::string user)
{
	// find which game this user belongs to
	int index = m_userGames[user];
	return m_games[index].getQuestionForUser(user);
}

// func sends the answer to the game and saves stats
SubmitAnswerResponse GameManager::submitAnswer(std::string user, unsigned int answerId)
{
	// find which game this user belongs to
	int index = m_userGames[user];
	// need current question id for stats
	Question question = m_games[index].getCurrentQuestionForUser(user);
	unsigned int answerTime = m_games[index].getAnswerTimeForUser(user);
	SubmitAnswerResponse response = m_games[index].submitAnswer(user, answerId);

	if (response.status == 1)
	{
		int correct = 0;
		int score = 0;
		if (answerId == response.correctAnswerId)
		{
			correct = 1;
			score = 10;
		}

		// save answer log for statistics later
		m_database->addAnswerToStats(user, question.getQuestionId(), answerTime, correct, score);
	}

	return response;
}

// func gets final results for the user game
GetGameResultsResponse GameManager::getGameResults(std::string user)
{
	// find which game this user belongs to
	int index = m_userGames[user];
	GetGameResultsResponse response;
	// only send results when everyone done
	if (m_games[index].isGameFinished())
	{
		response.status = 1;
		response.results = m_games[index].getGameResults();
	}
	else
	{
		response.status = 0;
	}
	return response;
}

// func makes the user leave the game
LeaveGameResponse GameManager::leaveGame(std::string user)
{
	// find which game this user belongs to
	int index = m_userGames[user];
	m_games[index].removePlayer(user);

	LeaveGameResponse response;
	response.status = 1;
	return response;
}
