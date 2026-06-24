BEGIN TRANSACTION;
CREATE TABLE IF NOT EXISTS "QUESTIONS" (
	"Id"	INTEGER NOT NULL UNIQUE,
	"Type"	TEXT,
	"Question"	TEXT NOT NULL,
	"Answers"	TEXT NOT NULL,
	"Correct_Answer"	INTEGER NOT NULL,
	PRIMARY KEY("Id" AUTOINCREMENT)
);
CREATE TABLE IF NOT EXISTS "QUESTION_FLAGS" (
	"Id"	INTEGER NOT NULL UNIQUE,
	"QuestionId"	INTEGER NOT NULL UNIQUE,
	"FlagImage"	BLOB NOT NULL,
	PRIMARY KEY("Id" AUTOINCREMENT),
	FOREIGN KEY("QuestionId") REFERENCES "QUESTIONS"("Id")
);
CREATE TABLE IF NOT EXISTS "Q_LOG" (
	"Id"	INTEGER NOT NULL UNIQUE,
	"UserName"	TEXT NOT NULL,
	"QuestionID"	INTEGER,
	"Answer_Time"	INTEGER NOT NULL,
	"Correct"	INTEGER NOT NULL,
	"Score"	INTEGER NOT NULL,
	PRIMARY KEY("Id" AUTOINCREMENT),
	FOREIGN KEY("QuestionID") REFERENCES "QUESTIONS",
	FOREIGN KEY("UserName") REFERENCES "USERS"("Username")
);
CREATE TABLE IF NOT EXISTS "USERS" (
	"Id"	INTEGER NOT NULL,
	"Username"	TEXT NOT NULL UNIQUE,
	"Password"	TEXT NOT NULL,
	"Email"	TEXT NOT NULL UNIQUE,
	"Address"	TEXT,
	"Phone"	TEXT,
	"DateOfBirth"	TEXT,
	"GamesPlayed" INTEGER DEFAULT 0,
	PRIMARY KEY("Id" AUTOINCREMENT)
);
INSERT INTO "QUESTIONS" ("Id","Type","Question","Answers","Correct_Answer") VALUES (1,'Geography','What is the capital of France?','Paris,London,Jerusalem,Moscow',0),
 (2,'Geography','What is the capital of The UK?','Paris,London,Jerusalem,Moscow',1),
 (3,'Geography','What is the capital of Israel?','Paris,London,Jerusalem,Moscow',2),
 (4,'Geography','What is the capital of Russia?','Paris,London,Jerusalem,Moscow',3),
 (5,'Geography','Which ocean is east of Africa?','Indian Ocean,Atlantic Ocean,Pacific Ocean,Arctic Ocean',0),
 (6,'Geography','Which country has the city Barcelona?','Spain,Italy,Portugal,France',0),
 (7,'Geography','What is the capital of Japan?','Tokyo,Seoul,Beijing,Bangkok',0),
 (8,'Geography','Which desert is in northern Africa?','Gobi,Sahara,Kalahari,Atacama',1),
 (9,'Geography','Which is the largest ocean on Earth?','Atlantic Ocean,Indian Ocean,Pacific Ocean,Arctic Ocean',2),
 (10,'Geography','Which continent is Brazil in?','Europe,South America,Africa,Asia',1),
 (11,'Geography','What is the capital of Italy?','Madrid,Paris,Berlin,Rome',3),
 (12,'Geography','Mount Everest is in which mountain range?','Alps,Andes,Himalayas,Rocky Mountains',2),
 (13,'Geography','What is the capital of Egypt?','Cairo,Rabat,Doha,Amman',0),
 (14,'Geography','Which country has the Great Barrier Reef?','Australia,Canada,India,Mexico',0),
 (15,'Geography','Which continent has the Sahara Desert?','Europe,Asia,Africa,South America',2),
 (16,'Geography','What is the capital of Canada?','Toronto,Ottawa,Vancouver,Montreal',1),
 (17,'Geography','Which river flows through London?','Thames,Seine,Danube,Nile',0),
 (18,'Geography','Which country has the city Berlin?','Austria,Switzerland,Germany,Poland',2),
 (19,'Geography','Which is the largest country by area?','Russia,China,Canada,Brazil',0),
 (20,'Geography','What is the capital of Spain?','Lisbon,Madrid,Barcelona,Seville',1),
 (21,'Geography','Which country is shaped like a boot?','Greece,Turkey,Italy,France',2),
 (22,'Geography','Which is the smallest continent?','Asia,Europe,Africa,Australia',3),
 (23,'Geography','What is the capital of Greece?','Athens,Rome,Sofia,Zagreb',0),
 (24,'Geography','Egypt is mostly located on which continent?','Asia,Africa,Europe,Australia',1),
 (25,'Geography','Which country has the city Rio de Janeiro?','Argentina,Chile,Brazil,Peru',2),
 (26,'Geography','Which sea is between Europe and Africa?','Red Sea,Black Sea,Baltic Sea,Mediterranean Sea',3),
 (27,'Geography','What is the capital of Norway?','Oslo,Stockholm,Helsinki,Copenhagen',0),
 (28,'Geography','Which country has the city Mumbai?','Pakistan,India,Nepal,Sri Lanka',1);
INSERT INTO "USERS" ("Id","Username","Password","Email","Address","Phone","DateOfBirth","GamesPlayed") VALUES (1,'Josh','Josh17#d','Josh@gmail.com','','','',0),
 (2,'Iddan','Idan4ik#','Idan1@gmail.com','','','',0),
 (3,'Idan','Idan1ik#','Jack17@gmail.com','chch,1,shsh','0123456789','01.02.2003',0),
 (4,'Lesha','!2345Gg#','Lesha1@cyber.il','shak,21,migdal','0123456789','01.02.2003',0);
CREATE VIEW "Q_STATISTICS" AS
SELECT
    ROW_NUMBER() OVER (ORDER BY q.Id) AS QStat_Id,
    q.Id AS Q_Id,
    SUM(CASE WHEN l.Correct = 1 THEN 1 ELSE 0 END) AS Correct,
    SUM(CASE WHEN l.Correct = 0 THEN 1 ELSE 0 END) AS Wrong,
    IFNULL(AVG(l.Answer_Time), 0) AS AvgAnswerTime,
    IFNULL(AVG(l.Score), 0) AS AvgScore,
    IFNULL(AVG(CASE WHEN l.Correct = 1 THEN l.Answer_Time END), 0) AS AvgCorrectTime
FROM QUESTIONS q
LEFT JOIN Q_LOG l ON q.Id = l.QuestionID
GROUP BY q.Id;
CREATE VIEW "U_STATISTICS" AS
SELECT
    u.Username AS UserName,
    SUM(CASE WHEN l.Correct = 1 THEN 1 ELSE 0 END) AS CorrectAnswers,
    SUM(CASE WHEN l.Correct = 0 THEN 1 ELSE 0 END) AS WrongAnswers,
    COUNT(l.Id) AS TotalAnswers,
    IFNULL(AVG(l.Answer_Time), 0) AS AvgAnswerTime,
    IFNULL(AVG(l.Score), 0) AS AvrageScore,
	IFNULL(SUM(l.Score),0) AS TotalScore,
    IFNULL(AVG(CASE WHEN l.Correct = 1 THEN l.Answer_Time END), 0) AS AvgCorrectTime,
	u.GamesPlayed AS GamesPlayed
FROM USERS u
LEFT JOIN Q_LOG l ON u.Username = l.UserName
GROUP BY u.Username;
CREATE VIEW "TOP_SCORES" AS
SELECT
	UserName AS Username,
	TotalScore AS Score
FROM U_STATISTICS
ORDER BY Score DESC
LIMIT 5;
COMMIT;
