using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using GUI.NetWork;


namespace GUI.Forms
{
    public partial class RoomsScreen : Form
    {
        public HomeScreen homescreen { get; set; }
        public Connector connector { get; set; }
        public string username;



        // func creates RoomsScreen screen object
        public RoomsScreen()
        {

            InitializeComponent();

        }
        // func asks server for data needed by this screen
        public void LoadScreen()
        {
            connector.GetRooms();
        }


        // func loads screen and subscribes events
        private void RoomsScreen_Load(object sender, EventArgs e)
        {
            connector.RoomsUpdated += OnRoomsUpdated;
            FormClosed += RoomsScreen_FormClosed;
            LoadScreen();
        }

        // func opens create room screen from rooms list
        private void CreateRoomButton_Click(object sender, EventArgs e)
        {
            // open small window for add the room
            // popup for room settings
            CreateRoomScreen create = new CreateRoomScreen();
            create.connector = connector;
            create.username = username;
            create.roomsscreen = this;
            using (create)
            {
                if (create.ShowDialog() == DialogResult.OK)
                {
                    OpenRoomScreen(create.CreatedRoomId, create.CreatedNumberOfQuestions, create.CreatedTimePerQuestion);
                }
            }
        }

        // func updates rooms list from server
        private void OnRoomsUpdated(List<RoomData> rooms)
        {
            BeginInvoke(new Action(() =>
            {
                RoomsList.Items.Clear();

                int i = 0;

                while (i < rooms.Count)
                {
                    // add room row to list
                    RoomsList.Items.Add(rooms[i]);
                    i++;
                }
            }));
        }

        // func joins the selected room from the list
        private void JoinRoomButton_Click(object sender, EventArgs e)
        {
            // selected item should be RoomData
            RoomData selectedRoom = RoomsList.SelectedItem as RoomData;

            if (selectedRoom == null)
            {
                MessageBox.Show("Please choose a room first");
                return;
            }

            int roomId = selectedRoom.roomId;
            RoomRequest request = new RoomRequest();
            request.roomid = roomId;
            connector.JoinRoom(request);
            OpenRoomScreen(roomId, selectedRoom.numberofquestionsingame, selectedRoom.timeperquestion);
        }

        // func returns from rooms list to home screen
        private void BackButton_Click(object sender, EventArgs e)
        {
            UnsubscribeEvents();

            if (homescreen != null)
            {
                homescreen.Show();
            }
            else
            {
                HomeScreen home = new HomeScreen();
                home.connector = connector;
                home.username = username;
                home.Show();
            }

            this.Hide();
        }

        // func handles OpenRoomScreen
        private void OpenRoomScreen(int roomId, int numberOfQuestions, int timePerQuestion)
        {
            // now this form stops listen rooms updates
            UnsubscribeEvents();

            // open waiting room screen
            RoomScreen room = new RoomScreen();
            room.connector = connector;
            room.roomid = roomId;
            room.username = username;
            room.numberOfQuestions = numberOfQuestions;
            room.timePerQuestion = timePerQuestion;
            room.Show();
            this.Hide();
        }

        // func cleans events when screen closes
        private void RoomsScreen_FormClosed(object sender, FormClosedEventArgs e)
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

            connector.RoomsUpdated -= OnRoomsUpdated;
        }
    }
}
