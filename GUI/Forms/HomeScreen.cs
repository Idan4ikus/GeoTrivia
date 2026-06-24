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
    public partial class HomeScreen : Form
    {
        public Connector connector;
        public string username;
        public LoginScreen loginscreen;
        public SignUpScreen signupscreen;
        private bool _isInternalClose = false;
        // func creates HomeScreen screen object
        public HomeScreen()
        {
            InitializeComponent();
        }

        // func loads screen and subscribes events
        private void HomeScreen_Load(object sender, EventArgs e)
        {
            NameLabel.Text = "Welcome " + username;
            NameLabel.AutoSize = true;
            NameLabel.Font = new Font("Ariel", 10, FontStyle.Bold);
        }

        // func closes the client from home screen
        private void btnExit_Click(object sender, EventArgs e)
        {
            _isInternalClose = true;
            this.Close();
        }

        // func cleans events when screen closes
        private void HomeScreen_FormClosing(object sender, FormClosingEventArgs e)
        {
            if (e.CloseReason == CloseReason.UserClosing && !_isInternalClose)
            {
                connector.CloseConnection();
            }
        }

        // func opens rooms screen from home screen
        private void RoomsButton_Click(object sender, EventArgs e)
        {
            RoomsScreen roomsscreen = new RoomsScreen();
            roomsscreen.connector = connector;
            roomsscreen.username = username;
            roomsscreen.Show();
            roomsscreen.homescreen = this;
            this.Hide();
        }

        // func opens statistics screen from home screen
        private void StatisticsButton_Click(object sender, EventArgs e)
        {
            // open stats with same user
            StatisticsScreen statistics = new StatisticsScreen();
            statistics.connector = connector;
            statistics.username = username;
            statistics.homescreen = this;
            statistics.Show();
            this.Hide();
        }
    }
}
