#pragma once
#include "IncludeMaster.h"


enum MessageType : byte
{
	MT_CLIENT_LOG_IN = 200,
	MT_CLIENT_UPDATE = 204,
	MT_CLIENT_FINISH = 207,
	MT_CLIENT_EXIT = 208,
	MT_SERVER_UPDATE = 101,
};


class Helper
{
public:


	static int getMessageTypeCode(SOCKET sc);
	static int getIntPartFromSocket(SOCKET sc, int bytesNum);
	static std::string getStringPartFromSocket(SOCKET sc, int bytesNum);
	static void sendData(SOCKET sc, std::string message);
	static void send_update_message_to_client(SOCKET sc, const std::string& file_content, const std::string& second_username, const std::string& all_users);
	static std::string GetWhole(SOCKET sc);
	static std::string getPaddedNumber(int num, int digits);
	void AddUser(std::string name,SOCKET sc);
	static std::string GetName(std::string msg);
	static int GetType(std::string msg);
	void checkIfData(std::string msg, std::string sender, SOCKET sc);
	static void WriteToFile(std::string data,std::string sender,std::string reciver);
	static std::string msgCreator(std::string data, std::string sender);
	static std::string ReadFromFile(std::string sender, std::string reciver);
	static std::string FileName(std::string sender, std::string reciver);
	void removeUser(std::string user);
	static char* getPartFromSocket(SOCKET sc, int bytesNum);
	static char* getPartFromSocket(SOCKET sc, int bytesNum, int flags);

	static void GetInfoFromData(SOCKET sc, int& type, int& length, std::vector<byte>& json);
	static void GetBinData(SOCKET sc, unsigned int& type,int& length2, std::vector<byte>& json);

	static void SendBinData(SOCKET sc, std::vector<byte> data);
private:

	std::unordered_set<std::string> _userlist;
	std::string GetAllUsers();


};


#ifdef _DEBUG
#include <stdio.h>
#define TRACE(msg, ...) printf(msg "\n", __VA_ARGS__);
#else
#define TRACE(msg, ...) printf(msg "\n", __VA_ARGS__);
#define TRACE(msg, ...)
#endif
