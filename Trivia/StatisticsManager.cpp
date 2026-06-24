#include "StatisticsManager.h"


// func keeps database pointer for statistics
StatisticManager::StatisticManager(IDataBase* data) :m_database(data)
{
}

// func gets top scores from database
std::vector <std::pair<std::string, int>>StatisticManager::getHighestScores()
{
    // just ask db and return it
    return m_database->getHighestScores();
}

// func collects all personal statistics for one user
std::vector<double> StatisticManager::getUserStatistics(std::string username)
{
    // ask db for all numbers one by one
    int TotalAnswers = m_database->getNumOfTotalAnswers(username);
    int CorrectAnswers = m_database->getNumOfCorrectAnswers(username);
    // wrong answers too, sad number
    int WrongAnswers = m_database->getNumOfWrongAnswers(username);
    int GamesPlayed = m_database->getNumOfPlayerGames(username);
    int PlayerScore = m_database->getPlayerScore(username);
    // average time goes last
    double AvrageTime = m_database->getPlayerAverageAnswerTime(username);

    // pack stats in same order GUI expects
    std::vector<double> score = { (double)TotalAnswers,(double)CorrectAnswers,(double)WrongAnswers,(double)GamesPlayed,(double)PlayerScore,AvrageTime };
    return score;
}
