using Newtonsoft.Json.Linq;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Net.Sockets;
using System.Text;
using System.Text.Json;
using Newtonsoft.Json;
using Newtonsoft.Json.Linq;
using GUI.NetWork;
using GUI.Forms;

namespace GUI.Forms
{
    public partial class LoginScreen : Form
    {
        public Connector connector { get; set; }
        public PrevScreen prevScreen { get; set; }
        private string currentUsername;
        // func creates LoginScreen screen object
        public LoginScreen()
        {

            InitializeComponent();

        }

        // func sends login request from login form
        private void LoginButton_Click(object sender, EventArgs e)
        {
            string username = UsernameBox.Text;
            string password = PasswordBox.Text;
            currentUsername = UsernameBox.Text;
            User user = new User();
            user.username = username;
            user.password = password;
            // take boxes and make login request
            LoginRequest login = new LoginRequest();
            login.username = user.username;
            login.password = user.password;
            //string json = BuildLoginJson(username, password);
            connector.Login(login);
        }

        // func handles login response from server
        private void OnLoginReceived(Answer answer)
        {
            BeginInvoke(new Action(() =>
            {
                if (answer.status == 1)
                {
                    // login ok, open home
                    HomeScreen home = new HomeScreen();
                    home.connector = this.connector;
                    home.username = currentUsername;
                    home.loginscreen = this;
                    home.signupscreen = null;

                    home.Show();
                    this.Hide();
                }
                else
                {
                    ErrorLabel.Text = "Shit";
                }
            }));
        }

        // func handles server error response
        private void OnErrorOccurred(Answer answer)
        {
            BeginInvoke(new Action(() =>
            {
                UsernameBox.Clear();
                PasswordBox.Clear();
                ErrorLabel.Text = answer.data["message"].ToString();
            }));
        
        }

        // func loads screen and subscribes events
        private void LoginScreen_Load(object sender, EventArgs e)
        {
            connector.LoginReceived += OnLoginReceived;
            connector.ErrorOccurred += OnErrorOccurred;
        }
    }

    public class User
    {
        public string username { get; set; }
        public string password { get; set; }

    }
}

