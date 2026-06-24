using GUI.NetWork;
using Microsoft.VisualBasic.ApplicationServices;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using static System.Runtime.InteropServices.JavaScript.JSType;


namespace GUI.Forms
{
    public partial class StatisticsScreen : Form
    {
        public Connector connector { get; set; }
        public string username { get; set; }
        public HomeScreen homescreen { get; set; }
        // func creates StatisticsScreen screen object
        public StatisticsScreen()
        {
            InitializeComponent();
        }
        // func loads screen and subscribes events
        private void StatisticsScreen_Load(object sender, EventArgs e)
        {
            connector.HighestStatsReceived += OnHighestScoresUpdated;
            connector.PersonalStatsRecived += OnPersonalStatsUpdtaed;
            FormClosed += StatisticsScreen_FormClosed;
        }

        // func asks server for highest scores
        private void HighestScoresButton_Click(object sender, EventArgs e)
        {
            // ask server, popup comes later
            connector.GetHighestUsers();
        }

        // func asks server for current user statistics
        private void PersonalStatsButton_Click(object sender, EventArgs e)
        {
            // request needs username only
            PersonalStatsRequest request = new PersonalStatsRequest();
            request.username = username;
            connector.GetPersonalStats(request);
        }

        // func shows highest scores from server
        private void OnHighestScoresUpdated(List<HighestUser> users)
        {
            BeginInvoke(new Action(() =>
            {
                // build simple text for scores popup
                // ugly text popup build
                string text = "";
                int i = 0;
                while (i < users.Count())
                {
                    text += (i + 1) + ". Username:" + users[i].username + ", Score:" + users[i].score + "\n";
                    i++;
                }
                MessageBox.Show(text, "Highest Scores");
            }));    
        }

        // func shows personal statistics from server
        private void OnPersonalStatsUpdtaed(UserStats stats)
        {
            // ignore stats if answer is not for this user
            if (stats.username == username)
            {
                BeginInvoke(new Action(() =>
                {
                    string text = "Total Answers:" + stats.totalAnswers;
                    text += "\nCorrect Answers:" + stats.correctAnswers;
                    text += "\nWrong Answers:" + stats.wrongAnswers;
                    text += "\nGames Played:" + stats.gamesPlayed;
                    text += "\nScore:" + stats.score;
                    text += "\nAvrage Answer Time:" + stats.avrageAnswerTime;
                    MessageBox.Show(text, stats.username + "'s Stats");
                }));
            }

        }

        // func returns from statistics to home screen
        private void BackButton_Click(object sender, EventArgs e)
        {
            // back to previous home screen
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

        // func cleans events when screen closes
        private void StatisticsScreen_FormClosed(object sender, FormClosedEventArgs e)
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

            connector.HighestStatsReceived -= OnHighestScoresUpdated;
            connector.PersonalStatsRecived -= OnPersonalStatsUpdtaed;
        }
    }
}
