#pragma once
#include "IncludeMaster.h"
#include "Room.h"
#ifndef JSONSERIALIZER


struct ErrorResponse
{
	std::string message;
};

struct LoginResponse
{
	unsigned int status;
};
struct SignupResponse
{
	unsigned int status;
};

struct LogoutResponse {
	unsigned int status;
};

struct GetRoomsResponse
{
	unsigned int status;
	std::vector<RoomData> rooms;
};

struct JoinRoomResponse
{
	unsigned int status;
};

struct CreateRoomResponse
{
	unsigned int status;
	unsigned int roomId;
};

struct GetPlayersInRoomResponse
{
	unsigned int roomId;
	std::string roomadmin;
	std::vector<std::string> players;
};

struct GetHighScoreResponse
{
	unsigned int status;
	std::vector<std::pair<std::string, int>> scores;
};

struct GetPersonalStatsResponse
{
	std::string username;
	unsigned int status;
	std::vector<double>statistics;
};

struct CloseRoomResponse
{
	unsigned int roomid;
	unsigned int status;
};

struct StartGameResponse
{
	unsigned int status;
};

struct GetRoomStateResponse
{
	unsigned int status;
	bool hasGameBegun;
	std::vector<std::string> players;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
};

struct LeaveRoomResponse
{
	unsigned int status;
};

struct PlayerResults
{
	std::string username;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	unsigned int averageAnswerTime;
};

struct GetQuestionResponse
{
	unsigned int status;
	std::string question;
	std::map<unsigned int, std::string> answers;
};

struct SubmitAnswerResponse
{
	unsigned int status;
	unsigned int correctAnswerId;
};

struct GetGameResultsResponse
{
	unsigned int status;
	std::vector<PlayerResults> results;
};

struct LeaveGameResponse
{
	unsigned int status;
};
#endif

class JsonResponsePacketSerializer
{
public:
	static std::vector<byte> serializeResponse(ErrorResponse);
	static std::vector<byte> serializeResponse(LoginResponse);
	static std::vector<byte> serializeResponse(SignupResponse);
	static std::vector<byte> serializeResponse(LogoutResponse);
	static std::vector<byte> serializeResponse(GetRoomsResponse);
	static std::vector<byte> serializeResponse(GetPlayersInRoomResponse);
	static std::vector<byte> serializeResponse(JoinRoomResponse);
	static std::vector<byte> serializeResponse(CreateRoomResponse);
	static std::vector<byte> serializeResponse(GetHighScoreResponse);
	static std::vector<byte> serializeResponse(GetPersonalStatsResponse);
	static std::vector<byte> serializeResponse(CloseRoomResponse);
	static std::vector<byte> serializeResponse(StartGameResponse);
	static std::vector<byte> serializeResponse(GetRoomStateResponse);
	static std::vector<byte> serializeResponse(LeaveRoomResponse);
	static std::vector<byte> serializeResponse(GetGameResultsResponse);
	static std::vector<byte> serializeResponse(SubmitAnswerResponse);
	static std::vector<byte> serializeResponse(GetQuestionResponse);
	static std::vector<byte> serializeResponse(LeaveGameResponse);

};
