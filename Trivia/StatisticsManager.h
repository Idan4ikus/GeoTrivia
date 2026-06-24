#pragma once
#include "IncludeMaster.h"
#include"IDataBase.h"


class StatisticManager {
public:
	StatisticManager(IDataBase* data);
	std::vector < std::pair<std::string, int>> getHighestScores();
	std::vector<double> getUserStatistics(std::string username);
private:
	IDataBase* m_database;
};
