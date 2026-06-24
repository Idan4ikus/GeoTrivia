namespace GUI.Forms
{
    partial class SignUpScreen
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            UsernameBox = new TextBox();
            PasswordBox = new TextBox();
            EmailBox = new TextBox();
            PhoneBox = new TextBox();
            DateOfBirthBox = new TextBox();
            SignUpButton = new Button();
            AddressBox = new TextBox();
            SuspendLayout();
            // 
            // UsernameBox
            // 
            UsernameBox.Location = new Point(158, 20);
            UsernameBox.Margin = new Padding(2, 2, 2, 2);
            UsernameBox.Name = "UsernameBox";
            UsernameBox.PlaceholderText = "Username";
            UsernameBox.Size = new Size(213, 23);
            UsernameBox.TabIndex = 0;
            // 
            // PasswordBox
            // 
            PasswordBox.Location = new Point(158, 51);
            PasswordBox.Margin = new Padding(2, 2, 2, 2);
            PasswordBox.Name = "PasswordBox";
            PasswordBox.PlaceholderText = "Password";
            PasswordBox.Size = new Size(213, 23);
            PasswordBox.TabIndex = 1;
            // 
            // EmailBox
            // 
            EmailBox.Location = new Point(158, 80);
            EmailBox.Margin = new Padding(2, 2, 2, 2);
            EmailBox.Name = "EmailBox";
            EmailBox.PlaceholderText = "Email";
            EmailBox.Size = new Size(213, 23);
            EmailBox.TabIndex = 2;
            // 
            // PhoneBox
            // 
            PhoneBox.Location = new Point(156, 138);
            PhoneBox.Margin = new Padding(2, 2, 2, 2);
            PhoneBox.Name = "PhoneBox";
            PhoneBox.PlaceholderText = "Phone *optional*";
            PhoneBox.Size = new Size(214, 23);
            PhoneBox.TabIndex = 4;
            // 
            // DateOfBirthBox
            // 
            DateOfBirthBox.Location = new Point(158, 166);
            DateOfBirthBox.Margin = new Padding(2, 2, 2, 2);
            DateOfBirthBox.Name = "DateOfBirthBox";
            DateOfBirthBox.PlaceholderText = "DateOfBirth *optional*";
            DateOfBirthBox.Size = new Size(213, 23);
            DateOfBirthBox.TabIndex = 5;
            // 
            // SignUpButton
            // 
            SignUpButton.Location = new Point(229, 188);
            SignUpButton.Margin = new Padding(2, 2, 2, 2);
            SignUpButton.Name = "SignUpButton";
            SignUpButton.Size = new Size(78, 20);
            SignUpButton.TabIndex = 6;
            SignUpButton.Text = "SignUp";
            SignUpButton.UseVisualStyleBackColor = true;
            SignUpButton.Click += SignUpButton_Click;
            // 
            // AddressBox
            // 
            AddressBox.Location = new Point(158, 108);
            AddressBox.Margin = new Padding(2, 2, 2, 2);
            AddressBox.Name = "AddressBox";
            AddressBox.PlaceholderText = "Address *optional*";
            AddressBox.Size = new Size(213, 23);
            AddressBox.TabIndex = 7;
            // 
            // SignUpScreen
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(560, 270);
            Controls.Add(AddressBox);
            Controls.Add(SignUpButton);
            Controls.Add(DateOfBirthBox);
            Controls.Add(PhoneBox);
            Controls.Add(EmailBox);
            Controls.Add(PasswordBox);
            Controls.Add(UsernameBox);
            Margin = new Padding(2, 2, 2, 2);
            Name = "SignUpScreen";
            Text = "SignUpScreen";
            Load += SignUpScreen_Load;
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private TextBox UsernameBox;
        private TextBox PasswordBox;
        private TextBox EmailBox;
        private TextBox PhoneBox;
        private TextBox DateOfBirthBox;
        private Button SignUpButton;
        private TextBox AddressBox;
    }
}