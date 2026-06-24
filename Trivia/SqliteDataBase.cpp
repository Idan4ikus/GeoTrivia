#include "SqliteDataBase.h"

sqlite3* db = nullptr;
std::string DBName = "DB\\Trivia.db";

const char* U_STATISTICS = "U_STATISTICS";
// func creates sqlite database object
SqliteDataBase::SqliteDataBase()
{
}
//const char* sql = "SELECT EXISTS(SELECT 1 FROM users WHERE username = ?);";
//// ... prepare statement and bind parameter ...
//if (sqlite3_step(stmt) == SQLITE_ROW) {
//    int exists = sqlite3_column_int(stmt, 0); // 1 if found, 0 if not
//}
// func checks if username exists in database
int SqliteDataBase::doesUserExit(std::string username)
{
	// SQL returns 1 if user exists and 0 if not
	std::string com = "SELECT EXISTS(SELECT 1 FROM USERS WHERE Username = ?)";

	int exists = 0;
	// sqlite statement thing
	sqlite3_stmt* stmt;
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	// bind username instead of putting it inside the SQL string
	// bind username into sql slot 1
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
	if (sqlite3_step(stmt) == SQLITE_ROW) {
		exists = sqlite3_column_int(stmt, 0); // 1 if found, 0 if not
	}
	std::cout << exists << std::endl;

	// close statement after query
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return exists;
}

// func checks if password matches username
int SqliteDataBase::doesPasswordMatch(std::string username, std::string password)
{

	// SQL checks if this username and password are on the same row
	std::string com = "SELECT 1 FROM USERS WHERE Username = ? AND  Password = ?";

	int exists = 0;
	sqlite3_stmt* stmt;
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	// bind both values to the two question marks
	sqlite3_bind_text(stmt, 1,username.c_str(),-1, SQLITE_TRANSIENT);
	sqlite3_bind_text(stmt, 2,password.c_str(),-1, SQLITE_TRANSIENT);
	if (sqlite3_step(stmt) == SQLITE_ROW) {
		exists = 1; // 1 if found, 0 if not
	}
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return exists;
}

// func inserts new user into database
int SqliteDataBase::AddNewUser(std::map<std::string, std::string> TheParameters)
{
	std::string sheilta = CreateTheSheilta("USERS", TheParameters);
	return AddToTable(sheilta);
}


// func gets geography questions from database
std::list<Question> SqliteDataBase::getQuestions(int Id)
{
	// Id here means how many questions the game needs
	std::string com = "SELECT Id, Question, Answers, Correct_Answer FROM QUESTIONS WHERE Type = 'Geography' COLLATE NOCASE ORDER BY RANDOM() LIMIT ?";
	std::list<Question> questions;

	sqlite3_stmt* stmt;
	int res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, Id);

	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Questions!!!!" << std::endl;
		return{};
	}

	// each row becomes question object
	// walk rows from sqlite
	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		// read one question row from DB
		int questionId = sqlite3_column_int(stmt, 0);
		std::string question = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
		std::string allanswers = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
		int correct = sqlite3_column_int(stmt, 3);

		std::vector<std::string> answers;
		std::string answer = "";
		// split answers from DB string like Paris,London...
		int i = 0;
		while (i < allanswers.size())
		{
			if (allanswers[i] == ',')
			{
				answers.push_back(answer);
				answer = "";
			}
			else
			{
				answer += allanswers[i];
			}
			i++;
		}
		if (answer != "")
		{
			answers.push_back(answer);
		}

		Question q(question, answers, correct, questionId);
		questions.push_back(q);
	}

	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return questions;
}

// func gets average answer time for user
double SqliteDataBase::getPlayerAverageAnswerTime(std::string username)
{
	// U_STATISTICS calculates this from Q_LOG
	std::string com = "SELECT AvgAnswerTime FROM U_STATISTICS WHERE UserName = ?";

	//	std::cout << com << std::endl;
		//com.append(name);
	sqlite3_stmt* stmt;
	char* error = nullptr;
	double res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Avrage Time!!!!" << std::endl;
		return{};
	}

	res = sqlite3_step(stmt);

	if (res == SQLITE_ROW) {
		res = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return res;

}

// func gets number of correct answers
int SqliteDataBase::getNumOfCorrectAnswers(std::string username)
{
	std::string com = "SELECT CorrectAnswers FROM U_STATISTICS WHERE UserName = ?";

	//	std::cout << com << std::endl;
		//com.append(name);
	sqlite3_stmt* stmt;
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Correct Answers!!!!" << std::endl;
		return{};
	}

	res = sqlite3_step(stmt);

	if (res == SQLITE_ROW) {
		res = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return res;

}

// func gets number of wrong answers
int SqliteDataBase::getNumOfWrongAnswers(std::string username)
{
	std::string com = "SELECT WrongAnswers FROM U_STATISTICS WHERE UserName = ?";

	//	std::cout << com << std::endl;
		//com.append(name);
	sqlite3_stmt* stmt;
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Wrong Answers!!!!" << std::endl;
		return{};
	}

	res = sqlite3_step(stmt);

	if (res == SQLITE_ROW) {
		res = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return res;

}

// func gets total answers count
int SqliteDataBase::getNumOfTotalAnswers(std::string username)
{
	std::string com = "SELECT TotalAnswers FROM U_STATISTICS WHERE UserName = ?";

	//	std::cout << com << std::endl;
		//com.append(name);
	sqlite3_stmt* stmt;
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Total Answers!!!!" << std::endl;
		return{};
	}

	res = sqlite3_step(stmt);

	if (res == SQLITE_ROW) {
		res = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return res;

}

// func gets games played count
int SqliteDataBase::getNumOfPlayerGames(std::string username)
{
	std::string com = "SELECT GamesPlayed FROM U_STATISTICS WHERE UserName = ?";

	//	std::cout << com << std::endl;
		//com.append(name);
	sqlite3_stmt* stmt;
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Games Played!!!!" << std::endl;
		return{};
	}

	res = sqlite3_step(stmt);

	if (res == SQLITE_ROW) {
		res = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return res;
}

// func gets total player score
int SqliteDataBase::getPlayerScore(std::string username)
{
	std::string com = "SELECT TotalScore FROM U_STATISTICS WHERE UserName = ?";

	//	std::cout << com << std::endl;
		//com.append(name);
	sqlite3_stmt* stmt;
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);
	res = sqlite3_prepare_v2(db, com.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);

	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Players Score!!!!" << std::endl;
		return{};
	}

	res = sqlite3_step(stmt);

	if (res == SQLITE_ROW) {
		res = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return res;
}

// func callback adds one top score row
int SqliteDataBase::CallBackScores(void* data, int argc, char** argv, char** azColName)
{
	std::vector<std::pair<std::string, int>>* Scores = static_cast<std::vector<std::pair<std::string, int>>*> (data);
	if (argv[0] == nullptr || argv[1] == nullptr)
	{
		return 0;
	}
	Scores->push_back(std::make_pair(argv[0], std::stoi(argv[1])));
	return 0;
}


// func reads top scores view from database
std::vector < std::pair<std::string, int>> SqliteDataBase::getHighestScores()
{
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);

	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Failed to open DB, Highest Scores" << std::endl;
		return{};
	}
	const char* sheilta = "SELECT * FROM TOP_SCORES";
	std::vector<std::pair<std::string, int>> Scores;
	// sqlite callback fills the Scores vector
	res = sqlite3_exec(db, sheilta, CallBackScores, &Scores, &error);
	if (res != SQLITE_OK) {
		db = nullptr;
		std::cout << "Failed to open DB " << error << std::endl;
		return{};
	}
	sqlite3_close(db);
	return Scores;
}


// func increases games played for user
void SqliteDataBase::increaseTheRooms(std::string username)
{
	// every started game adds one to GamesPlayed
	const char* sheilta = "UPDATE USERS SET GamesPlayed = IFNULL(GamesPlayed, 0) + 1 WHERE Username = ?";
	sqlite3_stmt* stmt = nullptr;
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);

	if (res != SQLITE_OK) {
		std::cout << "Failed to open DB " << sqlite3_errmsg(db) << std::endl;
		sqlite3_close(db);
		return;
	}
	res = sqlite3_prepare_v2(db, sheilta, -1, &stmt, nullptr);
	if (res != SQLITE_OK)
	{
		std::cout << "Failed to open DB " << sqlite3_errmsg(db) << std::endl;
		sqlite3_finalize(stmt);
		sqlite3_close(db);
		return;
	}
	// update only the row for this username
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
	res = sqlite3_step(stmt);
	if (res != SQLITE_DONE) {
		std::cout << "Failed to open DB " << sqlite3_errmsg(db) << std::endl;
		sqlite3_finalize(stmt);
		sqlite3_close(db);
		return;
	}

	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return;
}

// func inserts one answer row into Q_LOG
void SqliteDataBase::addAnswerToStats(std::string username, int questionId, int answerTime, int correct, int score)
{
	// Q_LOG is the table that personal statistics uses later
	const char* sheilta = "INSERT INTO Q_LOG (UserName, QuestionID, Answer_Time, Correct, Score) VALUES (?, ?, ?, ?, ?)";
	sqlite3_stmt* stmt = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);

	if (res != SQLITE_OK)
	{
		std::cout << "Failed to open DB " << sqlite3_errmsg(db) << std::endl;
		sqlite3_close(db);
		return;
	}

	res = sqlite3_prepare_v2(db, sheilta, -1, &stmt, nullptr);
	if (res != SQLITE_OK)
	{
		std::cout << "Failed to prepare Q_LOG insert " << sqlite3_errmsg(db) << std::endl;
		sqlite3_finalize(stmt);
		sqlite3_close(db);
		return;
	}

	// bind one full answer result
	sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 2, questionId);
	sqlite3_bind_int(stmt, 3, answerTime);
	sqlite3_bind_int(stmt, 4, correct);
	sqlite3_bind_int(stmt, 5, score);

	res = sqlite3_step(stmt);
	if (res != SQLITE_DONE)
	{
		std::cout << "Failed to insert Q_LOG " << sqlite3_errmsg(db) << std::endl;
	}

	sqlite3_finalize(stmt);
	sqlite3_close(db);
}

// func builds insert sql from map parameters
std::string SqliteDataBase::CreateTheSheilta(std::string Table_Name, std::map<std::string, std::string> TheParameters)
{
	std::string Columns = "(";
	std::string Values = "VALUES(";

	for (auto& pram : TheParameters)
	{
		Columns += pram.first + ",";
		Values += "'" + pram.second + "',";
	}

	std::string The_Sheilta = "INSERT INTO " + Table_Name + " " + Columns.substr(0, Columns.size() - 1) + ") " + Values.substr(0, Values.size() - 1) + ")";
	return The_Sheilta;
}
// func runs insert sql on database
int  SqliteDataBase::AddToTable(std::string The_Sheilta)
{
	char* error = nullptr;
	int res = sqlite3_open(DBName.c_str(), &db);

	if (res != SQLITE_OK) {
		std::cout << "Failed to open DB" << std::endl;
		sqlite3_close(db);
		return 0;
	}
	res = sqlite3_exec(db, The_Sheilta.c_str(), nullptr, nullptr, &error);
	if (res != SQLITE_OK) {
		std::cout << "Wrong sheilta" << error << std::endl;
		sqlite3_close(db);
		return 0;
	}
	sqlite3_close(db);
	return 1;

}
