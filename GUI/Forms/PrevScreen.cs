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
using GUI.Forms;

namespace GUI.Forms
{
    public partial class PrevScreen : Form
    {
        public Connector connector = new Connector();
        // func creates PrevScreen screen object
        public PrevScreen()
        {
            InitializeComponent();
        }

        // func opens login screen
        private void LoginButton_Click(object sender, EventArgs e)
        {
            LoginScreen loginscreen = new LoginScreen();
            loginscreen.connector = this.connector;
            loginscreen.Show();
            loginscreen.prevScreen = this;
            this.Hide();
        }

        // func opens signup screen
        private void SignUpButton_Click(object sender, EventArgs e)
        {
            SignUpScreen signupscreen = new SignUpScreen();
            signupscreen.connector = this.connector;
            signupscreen.Show();
            signupscreen.prevScreen = this;
            this.Hide();
        }
    }
}
