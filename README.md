# Trivia Idan 2026

Multiplayer trivia game with a C++ server, a C# WinForms client, TCP sockets, JSON packets, and SQLite.

The main client is `GUI`. The `TriviaGUI` folder is an older extra client, so most testing should be done with `GUI`.

## What Works

- Login and signup
- Create, join, leave, and close rooms
- Admin starts the game
- Geography questions from the database
- Question timer in the game screen
- Different question order for each player
- Final game results and winner text
- Answer logs and statistics in SQLite

## Project Folders

```text
Trivia       C++ server, handlers, managers, serializers, database code
GUI          main C# WinForms client
TriviaGUI    older extra GUI project
The Schema   design/schema files
Demo         demo files
```

## Main Files

```text
Trivia/Communicator.cpp
    accepts clients, reads packets, sends responses, broadcasts room updates

Trivia/JsonRequestPacketDeserializer.cpp
    turns request JSON into C++ request structs

Trivia/JsonResponsePacketSerializer.cpp
    turns server responses into binary packets

Trivia/RoomManager.cpp
    keeps rooms and room state

Trivia/GameManager.cpp
Trivia/Game.cpp
    creates games, gives questions, checks answers, builds results

Trivia/SqliteDataBase.cpp
    users, questions, answer logs, and statistics

GUI/NetWork/Connector.cs
    client socket, packet build/read, response parsing

GUI/Forms
    login, signup, home, rooms, waiting room, game, statistics
```

## Packet Format

Client and server packets use:

```text
1 byte  request/response code
4 bytes JSON length
N bytes JSON body
```

The 4 length bytes are big-endian.

Important codes:

```text
1  login
2  signup
4  personal stats
5  high scores
6  rooms list
7  create room
8  join room
9  players in room
10 start game
11 leave room
12 room state
13 close room
14 leave game
15 question
16 submit answer
17 game results
50 error
```


## Run

```text
1. Start Trivia/x64/Debug/Trivia.exe. 
2. Start the GUI client.
3. Login or create a user.
4. Create a room from one client.
5. Join the room from another client.
6. Start the game from the admin client.
7. Answer the questions.
8. Check results and statistics.
```

## Database

The SQLite database is in `Trivia/DB`.

It stores users, geography questions, answer logs, and statistics. If statistics do not update, start by checking `SqliteDataBase.cpp` and the `Q_LOG` insert.

## Things To Keep Matching

- Request and response codes in C++ and C#
- JSON field names in C++ and C#
- Packet length byte order
- One main reader for the client socket
- Room logic in room/game managers
- Packet send/read logic near `Communicator` and `Connector`
