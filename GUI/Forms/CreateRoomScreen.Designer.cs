namespace GUI.Forms
{
    partial class CreateRoomScreen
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
            NameBox = new TextBox();
            MaxPlayersBox = new TextBox();
            NumOfQuestionsBox = new TextBox();
            TimePerQuestionBox = new TextBox();
            CreateRoomButton = new Button();
            ErrorLabel = new Label();
            NameLabel = new Label();
            RoomIdLabel = new Label();
            SuspendLayout();
            // 
            // NameBox
            // 
            NameBox.Location = new Point(79, 104);
            NameBox.Name = "NameBox";
            NameBox.PlaceholderText = "RoomName";
            NameBox.Size = new Size(592, 23);
            NameBox.TabIndex = 0;
            // 
            // MaxPlayersBox
            // 
            MaxPlayersBox.Location = new Point(79, 136);
            MaxPlayersBox.Name = "MaxPlayersBox";
            MaxPlayersBox.PlaceholderText = "MaxPlayersInRoom";
            MaxPlayersBox.Size = new Size(592, 23);
            MaxPlayersBox.TabIndex = 1;
            // 
            // NumOfQuestionsBox
            // 
            NumOfQuestionsBox.Location = new Point(79, 165);
            NumOfQuestionsBox.Name = "NumOfQuestionsBox";
            NumOfQuestionsBox.PlaceholderText = "NumOfQuestions";
            NumOfQuestionsBox.Size = new Size(592, 23);
            NumOfQuestionsBox.TabIndex = 2;
            // 
            // TimePerQuestionBox
            // 
            TimePerQuestionBox.Location = new Point(79, 194);
            TimePerQuestionBox.Name = "TimePerQuestionBox";
            TimePerQuestionBox.PlaceholderText = "TimePerQuestion";
            TimePerQuestionBox.Size = new Size(592, 23);
            TimePerQuestionBox.TabIndex = 3;
            // 
            // CreateRoomButton
            // 
            CreateRoomButton.Location = new Point(97, 223);
            CreateRoomButton.Name = "CreateRoomButton";
            CreateRoomButton.Size = new Size(557, 113);
            CreateRoomButton.TabIndex = 4;
            CreateRoomButton.Text = "Create Room";
            CreateRoomButton.UseVisualStyleBackColor = true;
            CreateRoomButton.Click += CreateRoomButton_Click;
            // 
            // ErrorLabel
            // 
            ErrorLabel.AutoSize = true;
            ErrorLabel.Location = new Point(378, 355);
            ErrorLabel.Name = "ErrorLabel";
            ErrorLabel.Size = new Size(0, 15);
            ErrorLabel.TabIndex = 5;
            // 
            // NameLabel
            // 
            NameLabel.AutoSize = true;
            NameLabel.Location = new Point(136, 362);
            NameLabel.Name = "NameLabel";
            NameLabel.Size = new Size(0, 15);
            NameLabel.TabIndex = 6;
            // 
            // RoomIdLabel
            // 
            RoomIdLabel.AutoSize = true;
            RoomIdLabel.Location = new Point(445, 405);
            RoomIdLabel.Name = "RoomIdLabel";
            RoomIdLabel.Size = new Size(0, 15);
            RoomIdLabel.TabIndex = 7;
            // 
            // CreateRoomScreen
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(800, 450);
            Controls.Add(RoomIdLabel);
            Controls.Add(NameLabel);
            Controls.Add(ErrorLabel);
            Controls.Add(CreateRoomButton);
            Controls.Add(TimePerQuestionBox);
            Controls.Add(NumOfQuestionsBox);
            Controls.Add(MaxPlayersBox);
            Controls.Add(NameBox);
            Name = "CreateRoomScreen";
            Text = "CreateRoomScreen";
            Load += CreateRoomScreen_Load;
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private TextBox NameBox;
        private TextBox MaxPlayersBox;
        private TextBox NumOfQuestionsBox;
        private TextBox TimePerQuestionBox;
        private Button CreateRoomButton;
        private Label ErrorLabel;
        private Label NameLabel;
        private Label RoomIdLabel;
    }
}