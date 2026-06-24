using GUI.NetWork;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using static System.Windows.Forms.VisualStyles.VisualStyleElement.StartPanel;


namespace GUI.Forms
{
    public partial class RoomScreen : Form
    {
        public Connector connector { get; set; }
        public int roomid { get; set; }
        public string username { get; set; }
        public int numberOfQuestions { get; set; }
        public int timePerQuestion { get; set; }

        private string Admin;
        private bool openedNextScreen = false;
        private bool currentUserIsAdmin = false;
        // func creates RoomScreen screen object
        public RoomScreen()
        {
            InitializeComponent();
        }

        // func loads screen and subscribes events
        private void RoomScreen_Load(object sender, EventArgs e)
        {
            // hide admin buttons until server tells who admin is
            StartGameButton.Visible = false;
            CloseRoomButton.Visible = false;
            LeaveRoomButton.Visible = false;
            connector.PlayersUpdated += OnPlayersInRoomUpdated;
            connector.StartGameReceived += OnStartGameReceived;
            connector.CloseRoomReceived += OnCloseRoomReceived;
            connector.LeaveRoomReceived += OnLeaveRoomReceived;
            FormClosed += RoomScreen_FormClosed;
            LoadScreen();
        }

        // func asks server for data needed by this screen
        public void LoadScreen()
        {
            // ask players for this room id
            RoomRequest request = new RoomRequest();
            request.roomid = roomid;
            connector.GetPlayersInRoom(request);
        }


        // func updates players list and admin buttons
        private void OnPlayersInRoomUpdated(List<LoggedUser> users, int roomId)
        {
            // ignore updates from other rooms
            if (this.roomid == roomId)
            {
                BeginInvoke(new Action(() =>
                {
                    // redraw players list from zero
                    UsersList.Items.Clear();
                    bool isCurrentUserAdmin = false;

                    int i = 0;

                    // find admin and show admin-only buttons only for him
                    while (i < users.Count)
                    {
                        UsersList.Items.Add(users[i]);
                        if (users[i].isadmin == true)
                        {
                            Admin = users[i].username;
                        }

                        if (users[i].username == username && users[i].isadmin == true)
                        {
                            isCurrentUserAdmin = true;
                            Admin = users[i].username;
                        }

                        i++;
                    }

                    StartGameButton.Visible = isCurrentUserAdmin;
                    CloseRoomButton.Visible = isCurrentUserAdmin;
                    currentUserIsAdmin = isCurrentUserAdmin;
                    LeaveRoomButton.Visible = true;
                    LeaveRoomButton.Enabled = true;
                }));
            }
        }

        // func starts game when current user is admin
        private void StartGameButton_Click(object sender, EventArgs e)
        {
            StartGameButton.Enabled = false;
            connector.StartGame();
        }

        // func closes room when current user is admin
        private void CloseRoomButton_Click(object sender, EventArgs e)
        {
            connector.CloseRoom();
        }

        // func leaves room before game starts
        private void LeaveRoomButton_Click(object sender, EventArgs e)
        {
            LeaveRoomButton.Enabled = false;
            if (currentUserIsAdmin == true)
            {
                connector.CloseRoom();
            }
            else
            {
                connector.LeaveRoom();
            }
        }

        // func handles OnStartGameReceived
        private void OnStartGameReceived(Answer answer)
        {
            if (answer.status != 1)
            {
                BeginInvoke(new Action(() =>
                {
                    StartGameButton.Enabled = true;
                    MessageBox.Show("Could not start game");
                }));
                return;
            }

            BeginInvoke(new Action(() =>
            {
                OpenGameScreen();
            }));
        }

        // func handles OnCloseRoomReceived
        private void OnCloseRoomReceived(Answer answer)
        {
            BeginInvoke(new Action(() =>
            {
                OpenRoomsScreen();
            }));
        }

        // func handles leave room response
        private void OnLeaveRoomReceived(Answer answer)
        {
            BeginInvoke(new Action(() =>
            {
                if (answer.status == 1)
                {
                    OpenRoomsScreen();
                }
                else
                {
                    LeaveRoomButton.Enabled = true;
                    MessageBox.Show("Could not leave room");
                }
            }));
        }

        // func opens game screen and hides room screen
        private void OpenGameScreen()
        {
            // prevents double open if the server sends the event twice
            if (openedNextScreen == true)
            {
                return;
            }

            openedNextScreen = true;
            UnsubscribeEvents();

            // make game screen with same connector
            GameScreen game = new GameScreen();
            game.connector = connector;
            game.username = username;
            game.numberOfQuestions = numberOfQuestions;
            game.timePerQuestion = timePerQuestion;
            game.Show();
            this.Hide();
        }

        // func opens rooms screen and hides current screen
        private void OpenRoomsScreen()
        {
            // prevents double navigation after close room
            if (openedNextScreen == true)
            {
                return;
            }

            openedNextScreen = true;
            UnsubscribeEvents();

            // back to rooms with same socket
            RoomsScreen rooms = new RoomsScreen();
            rooms.connector = connector;
            rooms.username = username;
            rooms.Show();
            this.Hide();
        }

        // func cleans events when screen closes
        private void RoomScreen_FormClosed(object sender, FormClosedEventArgs e)
        {
            UnsubscribeEvents();
        }

        // func removes connector event handlers
        private void UnsubscribeEvents()
        {
            if (connector == null)
            {
                return;
            }

            connector.PlayersUpdated -= OnPlayersInRoomUpdated;
            connector.StartGameReceived -= OnStartGameReceived;
            connector.CloseRoomReceived -= OnCloseRoomReceived;
            connector.LeaveRoomReceived -= OnLeaveRoomReceived;
        }
    }

    public class LoggedUser
    {
        public string username { get; set; }
        public bool isadmin { get; set; } = false;

        public string DisplayText
        {
            get
            {
                if (isadmin == true)
                {
                    return "Username:" + username + "The Admin";
                }
                else
                    return "Username:" + username;
            }
        }

        
        // func returns text shown in list controls
        public override string ToString()
        {
            return DisplayText;
        }
    }
}
