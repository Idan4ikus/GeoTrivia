namespace GUI.Forms
{
    partial class GameScreen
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
            QuestionCounterLabel = new Label();
            QuestionTextLabel = new Label();
            AnswerButton0 = new Button();
            AnswerButton1 = new Button();
            AnswerButton2 = new Button();
            AnswerButton3 = new Button();
            StatusLabel = new Label();
            ResultsList = new ListBox();
            LeaveGameButton = new Button();
            BackToRoomsButton = new Button();
            TimeLeftLabel = new Label();
            SuspendLayout();
            // 
            // QuestionCounterLabel
            // 
            QuestionCounterLabel.AutoSize = true;
            QuestionCounterLabel.Font = new Font("Segoe UI", 11F, FontStyle.Bold);
            QuestionCounterLabel.Location = new Point(21, 20);
            QuestionCounterLabel.Name = "QuestionCounterLabel";
            QuestionCounterLabel.Size = new Size(87, 20);
            QuestionCounterLabel.TabIndex = 0;
            QuestionCounterLabel.Text = "Question 1";
            // 
            // QuestionTextLabel
            // 
            QuestionTextLabel.Font = new Font("Segoe UI", 14F, FontStyle.Bold);
            QuestionTextLabel.Location = new Point(21, 58);
            QuestionTextLabel.Name = "QuestionTextLabel";
            QuestionTextLabel.Size = new Size(740, 82);
            QuestionTextLabel.TabIndex = 1;
            QuestionTextLabel.Text = "Question";
            // 
            // AnswerButton0
            // 
            AnswerButton0.Location = new Point(25, 158);
            AnswerButton0.Name = "AnswerButton0";
            AnswerButton0.Size = new Size(356, 58);
            AnswerButton0.TabIndex = 2;
            AnswerButton0.Text = "Answer";
            AnswerButton0.UseVisualStyleBackColor = true;
            AnswerButton0.Click += AnswerButton_Click;
            // 
            // AnswerButton1
            // 
            AnswerButton1.Location = new Point(405, 158);
            AnswerButton1.Name = "AnswerButton1";
            AnswerButton1.Size = new Size(356, 58);
            AnswerButton1.TabIndex = 3;
            AnswerButton1.Text = "Answer";
            AnswerButton1.UseVisualStyleBackColor = true;
            AnswerButton1.Click += AnswerButton_Click;
            // 
            // AnswerButton2
            // 
            AnswerButton2.Location = new Point(25, 232);
            AnswerButton2.Name = "AnswerButton2";
            AnswerButton2.Size = new Size(356, 58);
            AnswerButton2.TabIndex = 4;
            AnswerButton2.Text = "Answer";
            AnswerButton2.UseVisualStyleBackColor = true;
            AnswerButton2.Click += AnswerButton_Click;
            // 
            // AnswerButton3
            // 
            AnswerButton3.Location = new Point(405, 232);
            AnswerButton3.Name = "AnswerButton3";
            AnswerButton3.Size = new Size(356, 58);
            AnswerButton3.TabIndex = 5;
            AnswerButton3.Text = "Answer";
            AnswerButton3.UseVisualStyleBackColor = true;
            AnswerButton3.Click += AnswerButton_Click;
            // 
            // StatusLabel
            // 
            StatusLabel.AutoSize = true;
            StatusLabel.Font = new Font("Segoe UI", 10F);
            StatusLabel.Location = new Point(25, 313);
            StatusLabel.Name = "StatusLabel";
            StatusLabel.Size = new Size(0, 19);
            StatusLabel.TabIndex = 6;
            // 
            // ResultsList
            // 
            ResultsList.FormattingEnabled = true;
            ResultsList.ItemHeight = 15;
            ResultsList.Location = new Point(25, 345);
            ResultsList.Name = "ResultsList";
            ResultsList.Size = new Size(736, 94);
            ResultsList.TabIndex = 7;
            // 
            // LeaveGameButton
            // 
            LeaveGameButton.Location = new Point(641, 19);
            LeaveGameButton.Name = "LeaveGameButton";
            LeaveGameButton.Size = new Size(120, 29);
            LeaveGameButton.TabIndex = 8;
            LeaveGameButton.Text = "Leave Game";
            LeaveGameButton.UseVisualStyleBackColor = true;
            LeaveGameButton.Click += LeaveGameButton_Click;
            // 
            // BackToRoomsButton
            // 
            BackToRoomsButton.Location = new Point(625, 455);
            BackToRoomsButton.Name = "BackToRoomsButton";
            BackToRoomsButton.Size = new Size(136, 34);
            BackToRoomsButton.TabIndex = 9;
            BackToRoomsButton.Text = "Back to Rooms";
            BackToRoomsButton.UseVisualStyleBackColor = true;
            BackToRoomsButton.Click += BackToRoomsButton_Click;
            // 
            // TimeLeftLabel
            // 
            TimeLeftLabel.AutoSize = true;
            TimeLeftLabel.Font = new Font("Segoe UI", 11F, FontStyle.Bold);
            TimeLeftLabel.Location = new Point(500, 24);
            TimeLeftLabel.Name = "TimeLeftLabel";
            TimeLeftLabel.Size = new Size(57, 20);
            TimeLeftLabel.TabIndex = 10;
            TimeLeftLabel.Text = "Time: 0";
            // 
            // GameScreen
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(784, 511);
            Controls.Add(TimeLeftLabel);
            Controls.Add(BackToRoomsButton);
            Controls.Add(LeaveGameButton);
            Controls.Add(ResultsList);
            Controls.Add(StatusLabel);
            Controls.Add(AnswerButton3);
            Controls.Add(AnswerButton2);
            Controls.Add(AnswerButton1);
            Controls.Add(AnswerButton0);
            Controls.Add(QuestionTextLabel);
            Controls.Add(QuestionCounterLabel);
            Name = "GameScreen";
            Text = "GameScreen";
            FormClosed += GameScreen_FormClosed;
            Load += GameScreen_Load;
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private Label QuestionCounterLabel;
        private Label QuestionTextLabel;
        private Button AnswerButton0;
        private Button AnswerButton1;
        private Button AnswerButton2;
        private Button AnswerButton3;
        private Label StatusLabel;
        private ListBox ResultsList;
        private Button LeaveGameButton;
        private Button BackToRoomsButton;
        private Label TimeLeftLabel;
    }
}
