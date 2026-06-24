#include "GameRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"


// func saves the game handler user and managers
GameRequestHandler::GameRequestHandler(RequestHandlerFactory& req, LoggedUser user)
	: m_handlerFactory(req), m_user(user), m_gameManager(req.getGameManager())
{
}

// func checks if this game request is allowed here
bool GameRequestHandler::isRequestRelevent(RequestInfo request)
{
	if (request.id == LEAVEGAME || request.id == GETQUESTION || request.id == SUBMITANSWER || request.id == GETGAMERESULTS)
		return true;
	return false;
}

// func routes the game request to the right function
RequestResult GameRequestHandler::handleRequest(RequestInfo request)
{
	switch (request.id)
	{
	case LEAVEGAME:
		return leaveGame(request);
	case GETQUESTION:
		return getQuestion(request);
	case SUBMITANSWER:
		return submitAnswer(request);
	case GETGAMERESULTS:
		return getGameResults(request);
	}

	ErrorResponse res;
	res.message = "Error:Not Valid Request";
	// packet result goes in here
	RequestResult req;
	req.response = JsonResponsePacketSerializer::serializeResponse(res);
	req.newHandler = this;
	return req;
}

// func gets a question for the user and serializes it
RequestResult GameRequestHandler::getQuestion(RequestInfo request)
{
	GetQuestionResponse response;
	try
	{
		// get the next question for this user
		// manager gives next question
	Question question = m_gameManager.getQuestionForUser(m_user.getUserName());
		// get all possible answers
		std::vector<std::string> answers = question.getPossibleAnswers();

		// status 1 means question exists
		response.status = 1;
		// question text
		response.question = question.getQuestion();

		int i = 0;
		// fill answer ids and answer text
		while (i < answers.size())
		{
			response.answers.insert({ i, answers[i] });
			i++;
		}
	}
	catch (const std::exception&)
	{
		// status 0 means no more questions
		// no question left, GUI should go results
		response.status = 0;
		response.question = "";
	}

	RequestResult result;
	result.response = JsonResponsePacketSerializer::serializeResponse(response);
	result.newHandler = this;
	return result;
}

// func deserializes answer id and submits it
RequestResult GameRequestHandler::submitAnswer(RequestInfo request)
{
	// deserialize answer id from json
	SubmitAnswerRequest submit = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(request.buffer);
	// manager checks answer and writes stats
	SubmitAnswerResponse response = m_gameManager.submitAnswer(m_user.getUserName(), submit.answerId);

	RequestResult result;
	result.response = JsonResponsePacketSerializer::serializeResponse(response);
	result.newHandler = this;
	return result;
}

// func asks manager for game results
RequestResult GameRequestHandler::getGameResults(RequestInfo request)
{
	// ask game manager if results are ready
	GetGameResultsResponse response = m_gameManager.getGameResults(m_user.getUserName());

	RequestResult result;
	result.response = JsonResponsePacketSerializer::serializeResponse(response);
	result.newHandler = this;
	return result;
}

// func leaves the game and returns user to menu
RequestResult GameRequestHandler::leaveGame(RequestInfo request)
{
	// mark user as left in the game
	LeaveGameResponse response = m_gameManager.leaveGame(m_user.getUserName());

	// after leaving game, user goes back to menu
	MenuRequestHandler* newHandler = m_handlerFactory.createMenuRequestHandler();
	newHandler->setUser(m_user.getUserName());

	RequestResult result;
	result.response = JsonResponsePacketSerializer::serializeResponse(response);
	result.newHandler = newHandler;
	return result;
}

// func returns the username inside this handler
std::string GameRequestHandler::getUserName()
{
	return m_user.getUserName();
}
