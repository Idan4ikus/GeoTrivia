#include "JsonRequestPacketDeserializer.h"
#include "json.hpp"
#include <iostream>
#include <string>
#include <cstdint>

using json = nlohmann::json;


// func deserializes login request json
LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(std::vector<byte> buffer)
{
	// turn json bytes into a normal string
	// bytes become json text
	std::string my_string(buffer.begin(), buffer.end());
	std::cout << my_string << std::endl;
	// parse the string as json object
	// json object now can be read
	json j = json::parse(my_string);
	// read login fields from json
	std::string username = j["username"];
	std::string password = j["password"];

	LoginRequest req;
	req.username = username;
	req.password = password;
	return req;
}

// func deserializes signup request json
SignupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(std::vector<byte> buffer)
{
	// turn json bytes into a normal string
	// bytes become json text
	std::string my_string(buffer.begin(), buffer.end());
	std::cout << my_string << std::endl;
	// parse signup json and take all signup fields
	// json object now can be read
	json j = json::parse(my_string);
	std::string username = j["username"];
	std::string password = j["password"];
	std::string email = j["email"];
	std::string address = j["address"];
	std::string phone = j["phone"];
	std::string dateofbirth = j["dateofbirth"];

	SignupRequest req;
	req.username = username;
	req.password = password;
	req.email = email;
	req.address = address;
	req.phone = phone;
	req.dateofbirth = dateofbirth;

	return req;
}

// func deserializes get players in room json
GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(std::vector<byte> buffer)
{
	// client sends room id as json
	// bytes become json text
	std::string my_string(buffer.begin(), buffer.end());
	std::cout << my_string << std::endl;
	// json object now can be read
	json j = json::parse(my_string);
	std::string roomid = j["roomid"];

	GetPlayersInRoomRequest req;
	req.roomId = std::stoi(roomid);
	return req;
}

// func deserializes join room json
JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(std::vector<byte> buffer)
{
	// join room needs only room id
	// bytes become json text
	std::string my_string(buffer.begin(), buffer.end());
	std::cout << my_string << std::endl;
	// json object now can be read
	json j = json::parse(my_string);
	std::string roomid = j["roomid"];

	JoinRoomRequest req;
	req.roomId = std::stoi(roomid);
	return req;
}

// func deserializes create room json
CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(std::vector<byte> buffer)
{
	// create room json comes from the GUI form
	// bytes become json text
	std::string my_string(buffer.begin(), buffer.end());
	std::cout << my_string << std::endl;
	std::cout << "Enter createroom" << std::endl;
	// json object now can be read
	json j = json::parse(my_string);
	// room fields must match the client Connector keys
	// room form fields come from GUI json
	std::string roomname = j["roomname"];
	std::string roomadmin = j["roomadmin"];
	std::string maxusers = j["maxplayers"];
	std::string questioncount;
	// noqig means number of questions in game
	// if old/new key mess happens, try fallback
	if (j["noqig"].is_null())
	{
		// old field name fallback
		questioncount = j["numberofquestionsingame"];
	}
	else
	{
		questioncount = j["noqig"];
	}
	std::string timeperquestion = j["timeperquestion"];
	CreateRoomRequest req;
	req.roomName = roomname;
	req.roomAdmin = roomadmin;
	req.maxUsers = std::stoi(maxusers);
	req.timePerQuestion = std::stoi(timeperquestion);
	// string numbers become real numbers here
	req.numOfQuestionsInGame = std::stoi(questioncount);
	return req;
}

// func deserializes personal stats json
PersonalStatsRequest JsonRequestPacketDeserializer::deserializePersonalStatsRequest(std::vector<byte> buffer)
{
	// stats request only needs username
	// bytes become json text
	std::string my_string(buffer.begin(), buffer.end());
	std::cout << "In Personal desirealizer" << my_string << std::endl;
	// json object now can be read
	json j = json::parse(my_string);
	std::string username = j["username"];

	PersonalStatsRequest req;
	req.username = username;
	return req;
}

// func deserializes submit answer json
SubmitAnswerRequest JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(std::vector<byte> buffer)
{
	// answer packet contains answerId
	// bytes become json text
	std::string my_string(buffer.begin(), buffer.end());
	std::cout << "In Submit answer desirealizer" << my_string << std::endl;
	// json object now can be read
	json j = json::parse(my_string);
	std::string answerid;
	// answerId can come as string or number
	if (j["answerId"].is_string())
		answerid = j["answerId"];
	else
		answerid = std::to_string((int)j["answerId"]);

	// final request object server handler uses
	SubmitAnswerRequest req;
	req.answerId = std::stoi(answerid);
	return req;
}
