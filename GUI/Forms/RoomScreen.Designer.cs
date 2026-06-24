namespace GUI.Forms
{
    partial class RoomScreen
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
            UsersList = new ListBox();
            CloseRoomButton = new Button();
            StartGameButton = new Button();
            LeaveRoomButton = new Button();
            SuspendLayout();
            // 
            // UsersList
            // 
            UsersList.FormattingEnabled = true;
            UsersList.ItemHeight = 15;
            UsersList.Location = new Point(12, 12);
            UsersList.Name = "UsersList";
            UsersList.Size = new Size(731, 319);
            UsersList.TabIndex = 0;
            // 
            // CloseRoomButton
            // 
            CloseRoomButton.Location = new Point(90, 358);
            CloseRoomButton.Name = "CloseRoomButton";
            CloseRoomButton.Size = new Size(244, 71);
            CloseRoomButton.TabIndex = 1;
            CloseRoomButton.Text = "CloseRoom";
            CloseRoomButton.UseVisualStyleBackColor = true;
            CloseRoomButton.Click += CloseRoomButton_Click;
            // 
            // StartGameButton
            // 
            StartGameButton.Location = new Point(373, 358);
            StartGameButton.Name = "StartGameButton";
            StartGameButton.Size = new Size(221, 71);
            StartGameButton.TabIndex = 2;
            StartGameButton.Text = "Start Game";
            StartGameButton.UseVisualStyleBackColor = true;
            StartGameButton.Click += StartGameButton_Click;
            // 
            // LeaveRoomButton
            // 
            LeaveRoomButton.Location = new Point(617, 358);
            LeaveRoomButton.Name = "LeaveRoomButton";
            LeaveRoomButton.Size = new Size(126, 71);
            LeaveRoomButton.TabIndex = 3;
            LeaveRoomButton.Text = "Leave Room";
            LeaveRoomButton.UseVisualStyleBackColor = true;
            LeaveRoomButton.Click += LeaveRoomButton_Click;
            // 
            // RoomScreen
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(800, 450);
            Controls.Add(LeaveRoomButton);
            Controls.Add(StartGameButton);
            Controls.Add(CloseRoomButton);
            Controls.Add(UsersList);
            Name = "RoomScreen";
            Text = "RoomScreen";
            Load += RoomScreen_Load;
            ResumeLayout(false);
        }

        #endregion

        private ListBox UsersList;
        private Button CloseRoomButton;
        private Button StartGameButton;
        private Button LeaveRoomButton;
    }
}
