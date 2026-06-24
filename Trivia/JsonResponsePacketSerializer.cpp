#include"JsonResponsePacketSerializer.h"

#include "json.hpp"
using json = nlohmann::json;

// func serializes login response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(LoginResponse response)
{
	// build json body
	// json box for response
	json j;
	// status tells client success or fail
	j["status"] = response.status;
	std::string jsonStr = j.dump();
	// build packet: code, size, json
	// packet bytes go here
	std::vector<byte> buffer;
	buffer.push_back(1); // login response code
	int size = static_cast<int>(jsonStr.size());
	buffer.push_back((size >> 24) & 0xFF); // first size byte
	buffer.push_back((size >> 16) & 0xFF); // second size byte
	buffer.push_back((size >> 8) & 0xFF); // third size byte
	buffer.push_back(size & 0xFF); // last size byte
	int i = 0;

	// copy json chars into packet
	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]); // json body byte
		i++;
	}

	return buffer;
}
// func serializes error response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(ErrorResponse response)
{
	json j;
	j["message"] = response.message;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(50); // error response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}
// func serializes signup response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(SignupResponse response)
{
	json j;
	j["status"] = response.status;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(2); // signup response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes logout response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(LogoutResponse response)
{
	json j;
	j["status"] = response.status;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(3); // logout response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes rooms list response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(GetRoomsResponse response)
{
	json j;

	// rooms are sent as json array
	j["Rooms"] = json::array();
	for (const auto& room : response.rooms)
	{
		// one room object for json array
		json roomObj;
		roomObj["RoomId"] = room.id;
		roomObj["RoomName"] = room.name;
		roomObj["RoomAdmin"] = room.roomAdmin;
		//roomObj["MaxPlayers"] = room.maxPlayers;
		roomObj["AmountOfQuestions"] = room.numOfQuestionsInGame;
		roomObj["TimePerQuestion"] = room.timePerQuestion;
		//roomObj["RoomStatus"] = room.status;
		j["Rooms"].push_back(roomObj);
	}
	std::string jsonStr = j.dump();
	// packet code 6 means rooms response
	std::vector<byte> buffer;
	buffer.push_back(6); // rooms list response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes players in room response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(GetPlayersInRoomResponse response)
{ 
	json j;
	
	int i = 0;
	j["RoomId"] = response.roomId;
	j["Admin"] = response.roomadmin;
	j["Users"] = json::array();
	for (const auto& usr : response.players)
	{
		j["Users"].push_back(usr);
	}
	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(9); // players in room response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	 i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes join room response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(JoinRoomResponse response)
{
	json j;
	j["status"] = response.status;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(8); // join room response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes create room response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(CreateRoomResponse response)
{
	json j;
	j["status"] = response.status;
	j["RoomId"] = response.roomId;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(7); // create room response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes high score response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(GetHighScoreResponse response)
{
	json j;
	j["HighestScores"] = json::array();
	for (const auto& pair : response.scores)
	{
		// one score row for json array
		json scoreObj;
		scoreObj["Username"] = pair.first;
		scoreObj["Score"] = pair.second;
		j["HighestScores"].push_back(scoreObj);
	}
	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(5); // high score response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
	
}

// func serializes personal stats response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(GetPersonalStatsResponse response)
{
	json j;
	std::cout << "Name inside the serielize" << response.username << std::endl;

	j["PersonalStats"] = json::array();
	json statsObj;
	statsObj["TotalAnswers"] = response.statistics[0];
	statsObj["CorrectAnswers"] = response.statistics[1];
	statsObj["WrongAnswers"] = response.statistics[2];
	statsObj["GamesPlayed"] = response.statistics[3];
	statsObj["Score"] = response.statistics[4];
	statsObj["AvrageAnswerTime"] = response.statistics[5];
	j["PersonalStats"].push_back(statsObj);
	j["Username"] = response.username;
	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(4); // personal stats response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes close room response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(CloseRoomResponse response)
{
	json j;
	j["status"] = response.status;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(13); // close room response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes start game response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(StartGameResponse response)
{
	json j;
	j["status"] = response.status;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(10); // start game response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes room state response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(GetRoomStateResponse response)
{
	json j;
	j["status"] = response.status;
	j["RoomState"] = json::array();
	json statsObj;
	statsObj["HasGameBegun"] = response.hasGameBegun;
	statsObj["NumOfQuestionsInGame"] = response.numOfQuestionsInGame;
	statsObj["TimePerQuestion"] = response.timePerQuestion;
	statsObj["Players"] = response.players;
	j["RoomState"].push_back(statsObj);
	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(12); // room state response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes leave room response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(LeaveRoomResponse response)
{
	json j;
	j["status"] = response.status;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(11); // leave room response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes final game results packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(GetGameResultsResponse response)
{
	json j;
	j["status"] = response.status;
	// final results for winner screen
	j["Results"] = json::array();
	for (const auto& result : response.results)
	{
		// one player result row
		json resultObj;
		resultObj["Username"] = result.username;
		resultObj["CorrectAnswersCount"] = result.correctAnswerCount;
		resultObj["WrongAnswerCount"] = result.wrongAnswerCount;
		resultObj["averageAnswerTime"] = result.averageAnswerTime;
		j["Results"].push_back(resultObj);
	}

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(17); // game results response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes submit answer response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(SubmitAnswerResponse response)
{
	json j;
	j["status"] = response.status;
	j["correctAnswerId"] = response.correctAnswerId;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(16); // submit answer response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes game question response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(GetQuestionResponse response)
{
	json j;
	// status tells GUI if question exists
	j["status"] = response.status;
	// question text
	j["question"] = response.question;
	// answers are sent by id so client knows what button was pressed
	j["Answers"] = json::object();
	for (const auto& answer : response.answers)
	{
		// answer id is key, text is value
		j["Answers"][std::to_string(answer.first)] = answer.second;
	}

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(15); // game question response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}

// func serializes leave game response packet
std::vector<byte> JsonResponsePacketSerializer::serializeResponse(LeaveGameResponse response)
{
	json j;
	j["status"] = response.status;

	std::string jsonStr = j.dump();
	std::vector<byte> buffer;
	buffer.push_back(14); // leave game response code
	int size = static_cast<int>(jsonStr.size());
	// write json length in packet header
	buffer.push_back((size >> 24) & 0xFF);
	buffer.push_back((size >> 16) & 0xFF);
	buffer.push_back((size >> 8) & 0xFF);
	buffer.push_back(size & 0xFF);
	int i = 0;

	while (i < jsonStr.size())
	{
		buffer.push_back(jsonStr[i]);
		i++;
	}

	return buffer;
}
