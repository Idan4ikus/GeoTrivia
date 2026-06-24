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


namespace GUI.Forms
{
    public partial class SignUpScreen : Form
    {
        public Connector connector { get; set; }
        public PrevScreen prevScreen { get; set; }
        public string currentUsername;
        // func creates SignUpScreen screen object
        public SignUpScreen()
        {
            InitializeComponent();

        }

        // func sends signup request from signup form
        private void SignUpButton_Click(object sender, EventArgs e)
        {
            string username = UsernameBox.Text;
            string password = PasswordBox.Text;
            string email = EmailBox.Text;
            string address = AddressBox.Text;
            string phone = PhoneBox.Text;
            string dateofbirth = DateOfBirthBox.Text;

            // take signup boxes into request
            SignUpRequest signup = new SignUpRequest();
            signup.username = username;
            signup.password = password;
            signup.addres = address;
            signup.email = email;
            signup.phone = phone;
            signup.dateofbirth = dateofbirth;

            connector.Signup(signup);


        }

        // func handles signup response from server
        private void OnSignUpReceived(Answer answer)
        {
            BeginInvoke(new Action(() =>
            {
                if (answer.status == 1)
                {
                    // signup ok, go home
                    HomeScreen home = new HomeScreen();
                    home.connector = this.connector;
                    home.username = currentUsername;
                    home.loginscreen = null;
                    home.signupscreen = this;

                    home.Show();
                    this.Hide();
                }
                else
                {
                    UsernameBox.Clear();
                    PasswordBox.Clear();
                }
            }));
        }

        // func loads screen and subscribes events
        private void SignUpScreen_Load(object sender, EventArgs e)
        {
            connector.SignUpReceived += OnSignUpReceived;
        }
    }
}
