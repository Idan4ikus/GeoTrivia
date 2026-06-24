#pragma once
#include "IncludeMaster.h"

#ifndef JSONREQUESTREQUEST

struct LoginRequest
{
	std::string username;
	std::string password;
};
struct SignupRequest
{
	std::string username;
	std::string password;
	std::string email;
	std::string address;
	std::string phone;
	std::string dateofbirth;
};
struct GetPlayersInRoomRequest {
	unsigned int roomId;
};
struct JoinRoomRequest {
	unsigned int roomId;
};

struct CreateRoomRequest {
	std::string roomName;
	std::string roomAdmin;
	unsigned int maxUsers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
};

struct PersonalStatsRequest {
	std::string username;
};

struct SubmitAnswerRequest {
	unsigned int answerId;
};

#endif

class JsonRequestPacketDeserializer
{
public:
	static LoginRequest deserializeLoginRequest(std::vector<byte> buffer);
	static SignupRequest deserializeSignupRequest(std::vector<byte> buffer);
	static GetPlayersInRoomRequest deserializeGetPlayersInRoomRequest(std::vector<byte>buffer);
	static JoinRoomRequest deserializeJoinRoomRequest(std::vector<byte>buffer);
	static CreateRoomRequest deserializeCreateRoomRequest(std::vector<byte>buffer);
	static PersonalStatsRequest deserializePersonalStatsRequest(std::vector<byte>buffer);
	static SubmitAnswerRequest deserializeSubmitAnswerRequest(std::vector<byte>buffer);


};
