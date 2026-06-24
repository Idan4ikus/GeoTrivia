using GUI.Forms;
using Microsoft.VisualBasic.Logging;
using Newtonsoft.Json;
using Newtonsoft.Json.Linq;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Net.Sockets;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;
using System.Web;


namespace GUI.NetWork
{
    public class Connector
    {
        private TcpClient client;
        private NetworkStream stream;
        private CancellationTokenSource _cts = new CancellationTokenSource();
        public event Action<Answer> LoginReceived;
        public event Action<Answer> SignUpReceived;
        public event Action<Answer> CreateRoomReceived;
        public event Action<Answer> ErrorOccurred;
        public event Action<List<RoomData>> RoomsUpdated;
        public event Action<List<LoggedUser>, int> PlayersUpdated;
        public event Action<List<HighestUser>> HighestStatsReceived;
        public event Action<UserStats> PersonalStatsRecived;
        public event Action<Answer> CloseRoomReceived;
        public event Action<Answer> StartGameReceived;
        public event Action<Answer> LeaveRoomReceived;
        public event Action<GetRoomStateResponse> RoomStateReceived;
        public event Action<Answer> LeaveGameReceived;
        public event Action<GameQuestion> GameQuestionReceived;
        public event Action<SubmitAnswerResult> SubmitAnswerReceived;
        public event Action<GameResultsResponse> GameResultsReceived;

        // func builds json for close
        public static string BuildCloseJson()
        {
            // make small json box
            var msg = new JObject();
            msg["close"] = 1;
            string json = msg.ToString(Formatting.None);
            return json;
        }

        // func builds json for login
        public static string BuildLoginJson(LoginRequest login)
        {
            // json box for request fields
            var log = new JObject();
            log["username"] = login.username;
            log["password"] = login.password;
            string json = log.ToString(Formatting.None);
            return json;
        }

        // func builds json for signup
        public static string BuildSignupJson(SignUpRequest signup)
        {
            var log = new JObject();
            log["username"] = signup.username;
            log["password"] = signup.password;
            log["email"] = signup.email;
            log["address"] = signup.addres;
            log["phone"] = signup.phone;
            log["dateofbirth"] = signup.dateofbirth;
            string json = log.ToString(Formatting.None);
            return json;
        }

        // func builds json for createroom
        public static string BuildCreateRoomJson(CreateRoomRequest create)
        {
            var log = new JObject();
            log["roomname"] = create.roomname;
            log["roomadmin"] = create.roomadmin;
            log["maxplayers"] = create.maxplayers;
            // this name must be same like server deserialize
            log["noqig"] = create.numberofquestionsingame;
            log["timeperquestion"] = create.timeperquestion;
            string json = log.ToString(Formatting.None);
            return json;
        }

        // func builds json for room
        public static string BuildRoomJson(RoomRequest room)
        {
            var log = new JObject();
            log["roomid"] = room.roomid.ToString();
            string json = log.ToString(Formatting.None);
            return json;
        }

        // func builds json for userstats
        public static string GetUserStatsJson(PersonalStatsRequest stats)
        {
            var log = new JObject();
            log["username"] = stats.username;
            string json = log.ToString(Formatting.None);
            return json;
        }

        // func builds json for submitanswer
        public static string BuildSubmitAnswerJson(int answerId)
        {
            JObject log = new JObject();
            log["answerId"] = answerId;
            string json = log.ToString(Formatting.None);
            return json;
        }


        // func sends close connection request
        public void CloseConnection()
        {
            string json = BuildCloseJson();
            byte[] message = BuildMessage(RequestCode.CloseConnection, json);

            SendMessage(message);
        }
        // func sends signup request
        public void Signup(SignUpRequest signup)
        {
            string json = BuildSignupJson(signup);
            byte[] message = BuildMessage(RequestCode.Signup, json);

            SendMessage(message);

        }


        // func sends login request
        public void Login(LoginRequest login)
        {
            string json = BuildLoginJson(login);
            byte[] message = BuildMessage(RequestCode.Login, json);

            SendMessage(message);
        }

        // func sends create room request
        public void CrateRoom(CreateRoomRequest create)
        {
            string json = BuildCreateRoomJson(create);
            byte[] message = BuildMessage(RequestCode.CreateRoom, json);
            SendMessage(message);

        }

        // func asks server for rooms
        public void GetRooms()
        {
            byte[] message = BuildMessage(RequestCode.GetRooms, "");
            SendMessage(message);

        }

        // func asks server for top scores
        public void GetHighestUsers()
        {
            byte[] message = BuildMessage(RequestCode.GetHighestScores, "");
            SendMessage(message);
        }

        // func sends join room request
        public void JoinRoom(RoomRequest room)
        {
            string json = BuildRoomJson(room);
            byte[] message = BuildMessage(RequestCode.JoinRoom, json);
            SendMessage(message);
        }

        // func asks server for players in room
        public void GetPlayersInRoom(RoomRequest room)
        {
            string json = BuildRoomJson(room);
            byte[] message = BuildMessage(RequestCode.GetPlayersInRoom, json);
            SendMessage(message);
        }


        // func asks server for personal statistics
        public void GetPersonalStats(PersonalStatsRequest getPersonalStats)
        {
            string json = GetUserStatsJson(getPersonalStats);
            byte[] message = BuildMessage(RequestCode.GetPersonalStats,json);
            SendMessage(message);
        }

        // func sends start game request
        public void StartGame()
        {
            byte[] message = BuildMessage(RequestCode.StartGame, "");
            SendMessage(message);
        }

        // func sends leave room request
        public void LeaveRoom()
        {
            byte[] message = BuildMessage(RequestCode.LeaveRoom, "");
            SendMessage(message);
        }

        // func asks server for room state
        public void GetRoomState()
        {
            byte[] message = BuildMessage(RequestCode.GetRoomState, "");
            SendMessage(message);
        }

        // func sends close room request
        public void CloseRoom()
        {
            byte[] message = BuildMessage(RequestCode.CloseRoom, "");
            SendMessage(message);
        }

        // func sends leave game request
        public void LeaveGame()
        {
            byte[] message = BuildMessage(RequestCode.LeaveGame, "");
            SendMessage(message);
        }

        // func asks server for game question
        public void GetQuestion()
        {
            byte[] message = BuildMessage(RequestCode.GetQuestion, "");
            SendMessage(message);
        }

        // func sends selected answer to server
        public void SubmitAnswer(int answerId)
        {
            string json = BuildSubmitAnswerJson(answerId);
            byte[] message = BuildMessage(RequestCode.SubmitAnswer, json);
            SendMessage(message);
        }

        // func asks server for game results
        public void GetGameResults()
        {
            byte[] message = BuildMessage(RequestCode.GetGameResults, "");
            SendMessage(message);
        }
        // func packs request code, size, and json body
        public byte[] BuildMessage(RequestCode code, string json)
        {
            // json body becomes bytes before adding protocol header
            byte[] jsonBytes = Encoding.UTF8.GetBytes(json);
            int size = jsonBytes.Length;
            // 5 bytes header then json body
            byte[] packet = new byte[5 + size];
            // first byte is request code
            packet[0] = (byte)code;
            // next four bytes are json size in big endian
            packet[1] = (byte)((size >> 24) & 0xFF);
            packet[2] = (byte)((size >> 16) & 0xFF);
            packet[3] = (byte)((size >> 8) & 0xFF);
            packet[4] = (byte)(size & 0xFF);
            // copy json bytes after the 5 byte header
            for (int i = 0; i < jsonBytes.Length; i++)
            {
                packet[5 + i] = jsonBytes[i];
            }
            return packet;
        }

        // func sends bytes to server
        public void SendMessage(byte[] message)
        {
            // one place actually writes to socket
            stream.Write(message, 0, message.Length);
        }

        // func reads one full server packet
        public Answer ReadAnswer()
        {
            // server response starts with one response code byte
            byte[] codeBytes = ReadExact(1);
            byte responseCode = codeBytes[0];

            // then four bytes say how long the json body is
            byte[] sizeBytes = ReadExact(4);

            // rebuild big endian size from four bytes
            int size =
                (sizeBytes[0] << 24) |
                (sizeBytes[1] << 16) |
                (sizeBytes[2] << 8) |
                sizeBytes[3];

            // after size is known, read only that exact json body
            byte[] jsonBytes = ReadExact(size);

            // json text after header is done
            string json = Encoding.UTF8.GetString(jsonBytes);
            JObject obj;

            if (size == 0)
                obj = new JObject();
            else
                obj = JObject.Parse(json);

            Answer answer = new Answer();

            // keep raw code and parsed json together
            answer.code = responseCode;
            answer.data = obj;

            if (obj["status"] != null)
            {
                answer.status = (int)obj["status"];
            }

            return answer;
        }

        // func reads exact amount of bytes from stream
        private byte[] ReadExact(int amount)
        {
            byte[] buffer = new byte[amount];
            int totalRead = 0;

            // stream can return only part of the data, so keep reading
            while (totalRead < amount)
            {
                int read = stream.Read(buffer, totalRead, amount - totalRead);

                if (read == 0)
                {
                    throw new Exception("Server disconnected");
                }

                totalRead += read;
            }

            // now buffer has exact amount
            return buffer;
        }
        // func connects to server and starts listener
        public void Connect(string ip, int port)
        {
            client = new TcpClient();
            client.Connect(ip, port);
            stream = client.GetStream();
            Task.Run(async () =>
            {
                try
                {
                    // listener waits for every server packet
                    while (!_cts.Token.IsCancellationRequested)
                    {
                        Answer answer = ReadAnswer();
                        HandleAnswer(answer);

                    }

                }
                catch (OperationCanceledException)
                {

                }
            }, _cts.Token);
        }

        // func routes server answer by response code
        private void HandleAnswer(Answer answer)
        {
            // every response code has its own event for the screens
            // login answer
            if (answer.code == 1)
            {
                LoginReceived?.Invoke(answer);
            }
            else if (answer.code == 2)
            {
                SignUpReceived?.Invoke(answer);
            }
            else if (answer.code == 4)
            {
                UserStats stats = ParsePersonalStats(answer);
                PersonalStatsRecived?.Invoke(stats);
            }
            else if(answer.code == 5)
            {
                List<HighestUser> highestUsers = ParseHighestUsers(answer);
                HighestStatsReceived?.Invoke(highestUsers);
            }
            else if (answer.code == 6)
            {
                // room list update
                List<RoomData> rooms = ParseRooms(answer);

                RoomsUpdated?.Invoke(rooms);
            }
            else if (answer.code == 7)
            {
                CreateRoomReceived?.Invoke(answer);
            }
            else if (answer.code == 9)
            {
                // players update for one room
                List<LoggedUser> players = ParsePlayers(answer);
                int roomid = ParseRoomId(answer);
                PlayersUpdated?.DynamicInvoke(players, roomid);
            }

            else if(answer.code == 10)
            {
                StartGameReceived?.Invoke(answer);
            }

            else if(answer.code == 11)
            {
                LeaveRoomReceived?.Invoke(answer);
            }

            else if(answer.code == 12)
            {
                GetRoomStateResponse state = ParseRoomState(answer);
                RoomStateReceived?.Invoke(state);
            }

            else if(answer.code == 13)
            {
                CloseRoomReceived?.Invoke(answer);
            }

            else if (answer.code == 14)
            {
                LeaveGameReceived?.Invoke(answer);
            }

            // question answer from server
            else if (answer.code == 15)
            {
                GameQuestion question = ParseGameQuestion(answer);
                GameQuestionReceived?.Invoke(question);
            }

            else if (answer.code == 16)
            {
                // answer submit result
                SubmitAnswerResult result = ParseSubmitAnswer(answer);
                SubmitAnswerReceived?.Invoke(result);
            }

            else if (answer.code == 17)
            {
                GameResultsResponse results = ParseGameResults(answer);
                GameResultsReceived?.Invoke(results);
            }

            else if (answer.code == 50)
            {
                ErrorOccurred?.Invoke(answer);
            }
            
        }

        // func parses rooms from server json
        private List<RoomData> ParseRooms(Answer answer)
        {
            // server sends rooms as array under Rooms
            JToken rooms = answer.data["Rooms"];
            List<RoomData> list = new List<RoomData>();

            int i = 0;

            while (i < rooms.Count())
            {
                // each json room becomes RoomData
                JToken room = rooms[i];

                RoomData data = new RoomData();

                data.roomId = (int)room["RoomId"];
                data.roomName = (string)room["RoomName"];
                data.roomAdmin = (string)room["RoomAdmin"];
                data.numberofquestionsingame = (int)room["AmountOfQuestions"];
                data.timeperquestion = (int)room["TimePerQuestion"];

                list.Add(data);

                i++;
            }

            return list;
        }
        // func parses personalstats from server json
        private UserStats ParsePersonalStats(Answer answer)
        {
            JToken statsArray = answer.data["PersonalStats"];
            JToken stats = statsArray[0];

            UserStats data = new UserStats();
            data.username = (string)answer.data["Username"];
            data.totalAnswers = (double)stats["TotalAnswers"];
            data.correctAnswers = (double)stats["CorrectAnswers"];
            data.wrongAnswers = (double)stats["WrongAnswers"];
            data.gamesPlayed = (double)stats["GamesPlayed"];
            data.score = (double)stats["Score"];
            data.avrageAnswerTime = (double)stats["AvrageAnswerTime"];

            return data;
        }
        // func parses roomid from server json
        private int ParseRoomId(Answer answer)
        {
            int roomid = (int)answer.data["RoomId"];
            return roomid;
        }


        // func parses players from server json
        private List<LoggedUser> ParsePlayers(Answer answer)
        {
            string admin = (string)answer.data["Admin"];
            JToken users = answer.data["Users"];
            List<LoggedUser> list = new List<LoggedUser>();
            int i = 0;

            while (i < users.Count())
            {
                JToken userdata = users[i];
                LoggedUser user = new LoggedUser();
                user.username = (string)userdata;

                if (user.username == admin)
                {
                    user.isadmin = true;
                }
                list.Add(user);
                i++;
            }

            return list;
        }

        // func parses roomstate from server json
        private GetRoomStateResponse ParseRoomState(Answer answer)
        {
            GetRoomStateResponse response = new GetRoomStateResponse();
            response.status = answer.status;
            response.players = new List<string>();

            JToken states = answer.data["RoomState"];
            if (states == null || states.Count() == 0)
            {
                return response;
            }

            JToken state = states[0];
            response.hasGameBegun = (bool)state["HasGameBegun"];
            response.numOfQuestionsInGame = (int)state["NumOfQuestionsInGame"];
            response.timePerQuestion = (int)state["TimePerQuestion"];

            JToken players = state["Players"];
            int i = 0;
            while (players != null && i < players.Count())
            {
                response.players.Add((string)players[i]);
                i++;
            }

            return response;
        }

        // func parses gamequestion from server json
        private GameQuestion ParseGameQuestion(Answer answer)
        {
            GameQuestion question = new GameQuestion();
            question.status = answer.status;
            question.question = "";
            question.answers = new List<GameAnswer>();

            // status 0 can come without a real question
            if (answer.data["question"] != null)
            {
                question.question = (string)answer.data["question"];
            }

            // Answers is an object: id -> text
            JObject answers = answer.data["Answers"] as JObject;
            if (answers == null)
            {
                return question;
            }

            IList<JProperty> properties = answers.Properties().ToList();
            int i = 0;
            // convert each json property into a button answer
            while (i < properties.Count)
            {
                GameAnswer gameAnswer = new GameAnswer();
                gameAnswer.answerId = int.Parse(properties[i].Name);
                gameAnswer.answerText = (string)properties[i].Value;
                question.answers.Add(gameAnswer);
                i++;
            }

            // keep buttons in answer id order
            question.answers.Sort((left, right) => left.answerId.CompareTo(right.answerId));
            return question;
        }

        // func parses submitanswer from server json
        private SubmitAnswerResult ParseSubmitAnswer(Answer answer)
        {
            SubmitAnswerResult result = new SubmitAnswerResult();
            result.status = answer.status;
            result.correctAnswerId = 0;

            if (answer.data["correctAnswerId"] != null)
            {
                result.correctAnswerId = (int)answer.data["correctAnswerId"];
            }

            return result;
        }

        // func parses gameresults from server json
        private GameResultsResponse ParseGameResults(Answer answer)
        {
            GameResultsResponse response = new GameResultsResponse();
            response.status = answer.status;
            response.results = new List<PlayerGameResult>();

            JToken results = answer.data["Results"];
            int i = 0;
            while (results != null && i < results.Count())
            {
                JToken resultData = results[i];
                PlayerGameResult result = new PlayerGameResult();
                result.username = (string)resultData["Username"];
                result.correctAnswerCount = (int)resultData["CorrectAnswersCount"];
                result.wrongAnswerCount = (int)resultData["WrongAnswerCount"];
                result.averageAnswerTime = (int)resultData["averageAnswerTime"];
                response.results.Add(result);
                i++;
            }

            return response;
        }

        // func parses highestusers from server json
        private List<HighestUser> ParseHighestUsers(Answer answer)
        {
            JToken users = answer.data["HighestScores"];
            List<HighestUser> list = new List<HighestUser>();
            int i = 0;

            while (i < users.Count())
            {
                JToken userdata = users[i];
                HighestUser user = new HighestUser();
                user.username = (string)userdata["Username"];
                user.score = (int)userdata["Score"];
                list.Add(user);
                i++;

            }

            return list;
        }
    }

        public class Answer
        {
            public int status { get; set; }
            public byte code { get; set; }
            public JObject data { get; set; }
        }

        public class HighestUser
        {
            public string username { get; set; }
            public int score { get; set; }
        }
        public class GetRoomStateResponse
        {
            public int status { get; set; }
            public bool hasGameBegun { get; set; }
            public int numOfQuestionsInGame { get; set; }
            public int timePerQuestion { get; set; }
            public List<string> players { get; set; }
        }

        public class GameAnswer
        {
            public int answerId { get; set; }
            public string answerText { get; set; }
        }

        public class GameQuestion
        {
            public int status { get; set; }
            public string question { get; set; }
            public List<GameAnswer> answers { get; set; }
        }

        public class SubmitAnswerResult
        {
            public int status { get; set; }
            public int correctAnswerId { get; set; }
        }

        public class PlayerGameResult
        {
            public string username { get; set; }
            public int correctAnswerCount { get; set; }
            public int wrongAnswerCount { get; set; }
            public int averageAnswerTime { get; set; }
        }

        public class GameResultsResponse
        {
            public int status { get; set; }
            public List<PlayerGameResult> results { get; set; }
        }

    public class LoginRequest
        {
            public string username { get; set; }
            public string password { get; set; }
        }

        public class SignUpRequest
        {
            public string username { get; set; }
            public string password { get; set; }
            public string email { get; set; }
            public string addres { get; set; }
            public string phone { get; set; }
            public string dateofbirth { get; set; }
        }

        public class CreateRoomRequest
        {
            public string roomname { get; set; }
            public string roomadmin { get; set; }
            public string numberofquestionsingame { get; set; }
            public string maxplayers { get; set; }
            public string timeperquestion { get; set; }

        }
        public class PersonalStatsRequest
        {
            public string username { get; set; }
        }

        public class UserStats
        {
            public string username {get;set;}
            public double totalAnswers { get; set; }
            public double correctAnswers { get; set; }
            public double wrongAnswers { get; set; }
            public double gamesPlayed { get; set; }
            public double score { get; set; }
            public double avrageAnswerTime { get; set; }
        }

        public class RoomRequest//Join or Get players
        {
            public int roomid;
        }

        public class RoomData
        {
            public int roomId { get; set; }
            public string roomName { get; set; }
            public string roomAdmin { get; set; }

            public int numberofquestionsingame { get; set; }
            //public int maxplayers { get; set; }
            public int timeperquestion { get; set; }
            public int status { get; set; }
            public string DisplayText
            {
                get
                {
                    return roomName + " | ID: " + roomId + " | Admin: " + roomAdmin + " | Questions: " + numberofquestionsingame + " | Time: " + timeperquestion;
                }
            }
            // func returns text shown in list controls
            public override string ToString()
            {
                return DisplayText;
            }
        }
        public enum RequestCode : byte
        {
            CloseConnection = 0,
            Login = 1,
            Signup = 2,
            GetPersonalStats = 4,
            GetHighestScores = 5,
            GetRooms = 6,
            CreateRoom = 7,
            JoinRoom = 8,
            GetPlayersInRoom = 9, 
            StartGame = 10,
            LeaveRoom = 11,
            GetRoomState = 12,
            CloseRoom = 13,
            LeaveGame = 14,
            GetQuestion = 15,
            SubmitAnswer = 16,
            GetGameResults = 17,
            Error = 50
        }
    }

