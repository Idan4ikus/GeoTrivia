#include "Helper.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <filesystem>
#include <cstdint> 
using std::string;
using namespace std;



// recieves the type code of the message from socket (3 bytes)
// and returns the code. if no message found in the socket returns 0 (which means the client disconnected)
// func reads the old text message type from socket
int Helper::getMessageTypeCode(SOCKET sc)
{
	char* s = getPartFromSocket(sc, 1);
	std::string msg(s);

	if (msg == "")
		return 0;

	int res = std::atoi(s);
	delete s;
	return  res;
}




// func sends old chat update message to client
void Helper::send_update_message_to_client(SOCKET sc, const string& file_content, const string& second_username, const string &all_users)
{
	const string code = std::to_string(MT_SERVER_UPDATE);
	const string current_file_size = getPaddedNumber(file_content.size(), 5);
	const string username_size = getPaddedNumber(second_username.size(), 2);
	const string all_users_size = getPaddedNumber(all_users.size(), 5);
	const string res = code + current_file_size + file_content + username_size + second_username + all_users_size + all_users;
	sendData(sc, res);
}

// recieve data from socket according byteSize
// returns the data as int
// func reads bytes from socket and converts them to int
int Helper::getIntPartFromSocket(SOCKET sc, int bytesNum)
{
	char* s = getPartFromSocket(sc, bytesNum, 0);
	return atoi(s);
}

// recieve data from socket according byteSize
// returns the data as string
// func reads bytes from socket as string
string Helper::getStringPartFromSocket(SOCKET sc, int bytesNum)
{
	char* s = getPartFromSocket(sc, bytesNum, 0);
	string res(s);
	return res;
}

// return string after padding zeros if necessary
// func pads a number with zeros
string Helper::getPaddedNumber(int num, int digits)
{
	std::ostringstream ostr;
	ostr << std::setw(digits) << std::setfill('0') << num;
	return ostr.str();

}

// recieve data from socket according byteSize
// this is private function
// func reads a part from socket with default flags
char* Helper::getPartFromSocket(SOCKET sc, int bytesNum)
{
	return getPartFromSocket(sc, bytesNum, 0);
}

// func reads exact raw bytes from socket
char* Helper::getPartFromSocket(SOCKET sc, int bytesNum, int flags)
{

	// no bytes means empty string
	if (bytesNum == 0)
	{
		return (char*)"";
	}

	char* data = new char[bytesNum + 1];
	int res = recv(sc, data, bytesNum, flags);

	if (res == INVALID_SOCKET)
	{
		std::string s = "Error while recieving from socket: ";
		s += std::to_string(sc);
		throw std::exception(s.c_str());
	}

	data[bytesNum] = 0;
	return data;
}

// func reads trivia packet code, size, and json body
void Helper::GetBinData(SOCKET sc, unsigned int& type,int& length2, std::vector<byte>& json)
{
	auto readExact = [](SOCKET socket, char* data, int bytesToRead)
	{
		int totalRead = 0;
		while (totalRead < bytesToRead)
		{
			int bytesReceived = recv(socket, data + totalRead, bytesToRead - totalRead, 0);
			if (bytesReceived == 0)
			{
				return false;
			}
			if (bytesReceived == SOCKET_ERROR)
			{
				throw std::exception("Error while receiving from socket");
			}
			totalRead += bytesReceived;
		}
		return true;
	};

	type = 0;
	length2 = 0;
	json.clear();

	std::vector<byte> bintype(1);
	if (!readExact(sc, reinterpret_cast<char*>(bintype.data()), 1))
	{
		return;
	}

	type = bintype[0];
	std::cout << type << std::endl;

	std::vector<byte> binlength(4);
	if (!readExact(sc, reinterpret_cast<char*>(binlength.data()), 4))
	{
		type = 0;
		return;
	}

	int length = ((unsigned int)binlength[0] << 24) |
		((unsigned int)binlength[1] << 16) |
		((unsigned int)binlength[2] << 8) |
		((unsigned int)binlength[3]);

	length2 = length;
	std::cout << "The Length:" << length << std::endl;
	if (length != 0)
	{
		json.resize(length);
		if (!readExact(sc, reinterpret_cast<char*>(json.data()), length))
		{
			type = 0;
			json.clear();
		}
	}
}

// func removes user from old user list
void Helper::removeUser(string user)
{
	_userlist.erase(user);
}
// send data to socket
// this is private function
// func sends old text message to socket
void Helper::sendData(SOCKET sc, std::string message)
{
	const char* data = message.c_str();
	cout << data << endl;

	if (send(sc, data, message.size(), 0) == INVALID_SOCKET)
	{
		throw std::exception("Error while sending message to client");
	}
}

// func sends trivia binary packet to socket
void Helper::SendBinData(SOCKET sc, std::vector<byte> data)
{
	char* char_data = reinterpret_cast<char*>(data.data());

	if (send(sc, char_data, data.size(), 0) == INVALID_SOCKET)
	{
		throw std::exception("Error while sending message to client");
	}
}

// func reads a whole old text message from socket
string Helper::GetWhole(SOCKET sc)
{
	vector<char> buffer(2048);
	int recive = recv(sc, buffer.data(), buffer.size(), 0);
	if (recive == 0)
			return "";
	else if (recive == SOCKET_ERROR)
	{
		closesocket(sc);	
		throw runtime_error("There is a problem with the server");
	}
	string result(buffer.begin(), buffer.begin() + recive);
	return result;
}

// func adds user to old helper user list
void Helper::AddUser(string name,SOCKET sc)
{
	if (_userlist.find(name) != _userlist.end())
		throw exception("User Already exists");
	else
		_userlist.insert(name);
	string allusers = Helper::GetAllUsers();
	Helper::send_update_message_to_client(sc, "", "", allusers);
	return;
}

// func joins all old helper users into one string
string Helper::GetAllUsers()
{
	string users = "";
	for (auto i : _userlist)
		users += i + "&";
	if(users != "")
		users.erase(users.size() - 1);
	return users;

}

// func gets sender name from old text message
string Helper::GetName(string msg)
{
	return msg.substr(5);
}

// func gets message type from old text message
int Helper::GetType(string msg)
{
	return stoi(msg.substr(0,3));
}

// func checks old chat data and sends update
void Helper::checkIfData(string msg,string sender,SOCKET sc)
{
	Helper help;
	std::string filename = "";
	string reciver = "", thedata = "";
	int lenofname = stoi(msg.substr(3, 5));
	int calc = (5 + lenofname);
	int check = stoi(msg.substr(calc, calc+5));
	reciver = msg.substr(5, lenofname);
	string allusers =  Helper::GetAllUsers();
	if ((check == 0) && lenofname == 0)
	{
		send_update_message_to_client(sc, "", "", allusers);
	}
	else if ((check == 0))
	{
		string mid = ReadFromFile(sender, reciver);
		send_update_message_to_client(sc, mid, reciver, allusers);
	}
	else
	{
		reciver = msg.substr(5, lenofname);
		thedata = msg.substr(calc + 5, check + 1);
		WriteToFile(thedata, sender, reciver);
		string mid = ReadFromFile(sender, reciver);
		send_update_message_to_client(sc, mid, reciver, allusers);
	}
	return;

}

// func reads old chat file between two users
string Helper::ReadFromFile(std::string sender, std::string reciver)
{
	string filename = FileName(sender, reciver);

	ifstream datafile(filename, ios::out | ios::app);

	string line;
	string fulldata = "";

	while (getline(datafile, line)) {
		fulldata += line;
	}
	datafile.close();

	return fulldata;
}

// func builds old chat filename from two usernames
string Helper::FileName(std::string sender, std::string reciver)
{
	std::vector<std::string> two_strings = { sender,reciver };
	sort(two_strings.begin(), two_strings.end());

	string filename = two_strings[0] + "&" + two_strings[1] + ".txt";
	return filename;
}

// func writes old chat message to file
void Helper::WriteToFile(std::string data,string sender,string reciver)
{

	string filename = FileName(sender, reciver);
	ofstream outputFile(filename,ios::out| ios::app);
	string themsg = msgCreator(data, sender);
	if (outputFile.is_open()) {
		std::cout << "File '" << filename << "' created successfully." << std::endl;

		
		outputFile <<themsg<< std::endl;

		
		outputFile.close();
	}
	else {
		std::cerr << "Error creating the file." << std::endl;
	}
	return;
}

// func builds old chat message format
string Helper::msgCreator(std::string data, std::string sender)
{
	return "&MAGSH_MESSAGE&&Author&" + sender + "&DATA&" + data;
}
