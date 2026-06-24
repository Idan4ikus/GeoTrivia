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
using GUI.NetWork; 

namespace GUI.Forms
{
    public partial class CreateRoomScreen : Form
    {
        public RoomsScreen roomsscreen { get; set; }
        public Connector connector { get; set; }
        public string username;
        public int CreatedRoomId { get; private set; }
        public int CreatedNumberOfQuestions { get; private set; }
        public int CreatedTimePerQuestion { get; private set; }
        // func creates CreateRoomScreen screen object
        public CreateRoomScreen()
        {
            InitializeComponent();

        }

        // func validates room fields and sends create room request
        private void CreateRoomButton_Click(object sender, EventArgs e)
        {
            // clear old error text
            ErrorLabel.Text = "";

            // numbers from text boxes go here
            int maxPlayers = 0;
            int numberOfQuestions = 0;
            int timePerQuestion = 0;

            // room name must not be empty
            if (NameBox.Text.Trim() == "")
            {
                ErrorLabel.Text = "Enter room name";
                return;
            }

            // all numeric values must be positive before sending to server
            if (!int.TryParse(MaxPlayersBox.Text, out maxPlayers) || maxPlayers < 1)
            {
                ErrorLabel.Text = "Max players must be a positive number";
                return;
            }

            if (!int.TryParse(NumOfQuestionsBox.Text, out numberOfQuestions) || numberOfQuestions < 1)
            {
                ErrorLabel.Text = "Questions must be a positive number";
                return;
            }

            if (!int.TryParse(TimePerQuestionBox.Text, out timePerQuestion) || timePerQuestion < 1)
            {
                ErrorLabel.Text = "Time must be a positive number";
                return;
            }

            // make request object for connector
            CreateRoomRequest create = new CreateRoomRequest();
            create.roomname = NameBox.Text.Trim();
            create.roomadmin = username;
            // request object still stores these as strings for the connector json
            create.maxplayers = maxPlayers.ToString();
            create.numberofquestionsingame = numberOfQuestions.ToString();
            create.timeperquestion = timePerQuestion.ToString();

            CreateRoomButton.Enabled = false;
            connector.CrateRoom(create);
        }
        // func handles OnCreateRoomReceived
        private void OnCreateRoomReceived(Answer answer)
        {
            BeginInvoke(new Action(() =>
            {
                if (answer.status == 1)
                {
                    // server returned RoomId, now rooms screen can open it
                    CreatedRoomId = (int)answer.data["RoomId"];
                    int numberOfQuestions = 0;
                    int timePerQuestion = 0;
                    int.TryParse(NumOfQuestionsBox.Text, out numberOfQuestions);
                    int.TryParse(TimePerQuestionBox.Text, out timePerQuestion);
                    CreatedNumberOfQuestions = numberOfQuestions;
                    CreatedTimePerQuestion = timePerQuestion;

                    // tell parent screen create worked
                    DialogResult = DialogResult.OK;
                    connector.CreateRoomReceived -= OnCreateRoomReceived;
                }
                else
                {
                    CreateRoomButton.Enabled = true;
                    // clear the text boxes after failed create room
                    int i = 0;
                    while (i < this.Controls.Count)
                    {
                        Control ctrl = this.Controls[i];
                        if (ctrl is TextBox)
                        {
                            ((TextBox)ctrl).Clear();
                        }
                        i++;
                    }
                    ErrorLabel.Text = "Error";
                }
            }));
        }
        // func handles create room error response
        private void OnCreateRoomError(Answer answer)
        {
            BeginInvoke(new Action(() =>
            {
                CreateRoomButton.Enabled = true;
                if (answer.data["message"] != null)
                {
                    ErrorLabel.Text = answer.data["message"].ToString();
                }
                else
                {
                    ErrorLabel.Text = "Error";
                }
            }));
        }

        // func loads screen and subscribes events
        private void CreateRoomScreen_Load(object sender, EventArgs e)
        {
            connector.CreateRoomReceived += OnCreateRoomReceived;
            connector.ErrorOccurred += OnCreateRoomError;
            FormClosed += CreateRoomScreen_FormClosed;
        }

        // func cleans events when screen closes
        private void CreateRoomScreen_FormClosed(object sender, FormClosedEventArgs e)
        {
            connector.CreateRoomReceived -= OnCreateRoomReceived;
            connector.ErrorOccurred -= OnCreateRoomError;
        }
    }

    public class Room
    {
        public string roomname { get; set; }
        public string roomadmin { get; set; }
        public string numberofquestionsingame { get; set; }
        public string maxplayers { get; set; }
        public string timeperquestion { get; set; }
    }
}
