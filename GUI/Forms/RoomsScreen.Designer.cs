namespace GUI.Forms
{
    partial class RoomsScreen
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
            RoomsList = new ListBox();
            CreateRoomButton = new Button();
            JoinRoomButton = new Button();
            BackButton = new Button();
            SuspendLayout();
            // 
            // RoomsList
            // 
            RoomsList.FormattingEnabled = true;
            RoomsList.ItemHeight = 15;
            RoomsList.Location = new Point(36, 26);
            RoomsList.Margin = new Padding(2);
            RoomsList.Name = "RoomsList";
            RoomsList.Size = new Size(495, 184);
            RoomsList.TabIndex = 0;
            // 
            // CreateRoomButton
            // 
            CreateRoomButton.Location = new Point(91, 230);
            CreateRoomButton.Margin = new Padding(2);
            CreateRoomButton.Name = "CreateRoomButton";
            CreateRoomButton.Size = new Size(109, 20);
            CreateRoomButton.TabIndex = 1;
            CreateRoomButton.Text = "Create Room\r\n";
            CreateRoomButton.UseVisualStyleBackColor = true;
            CreateRoomButton.Click += CreateRoomButton_Click;
            // 
            // JoinRoomButton
            // 
            JoinRoomButton.Location = new Point(374, 230);
            JoinRoomButton.Name = "JoinRoomButton";
            JoinRoomButton.Size = new Size(75, 23);
            JoinRoomButton.TabIndex = 2;
            JoinRoomButton.Text = "Join Room";
            JoinRoomButton.UseVisualStyleBackColor = true;
            JoinRoomButton.Click += JoinRoomButton_Click;
            // 
            // BackButton
            // 
            BackButton.Location = new Point(241, 230);
            BackButton.Name = "BackButton";
            BackButton.Size = new Size(75, 23);
            BackButton.TabIndex = 3;
            BackButton.Text = "Back";
            BackButton.UseVisualStyleBackColor = true;
            BackButton.Click += BackButton_Click;
            // 
            // RoomsScreen
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(560, 270);
            Controls.Add(BackButton);
            Controls.Add(JoinRoomButton);
            Controls.Add(CreateRoomButton);
            Controls.Add(RoomsList);
            Margin = new Padding(2);
            Name = "RoomsScreen";
            Text = "RoomsScreen";
            Load += RoomsScreen_Load;
            ResumeLayout(false);
        }

        #endregion

        private ListBox RoomsList;
        private Button CreateRoomButton;
        private Button JoinRoomButton;
        private Button BackButton;
    }
}
