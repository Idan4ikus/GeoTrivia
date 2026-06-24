namespace GUI.Forms
{
    partial class StatisticsScreen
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
            PersonalStatsButton = new Button();
            HighestScoresButton = new Button();
            BackButton = new Button();
            SuspendLayout();
            // 
            // PersonalStatsButton
            // 
            PersonalStatsButton.Location = new Point(12, 28);
            PersonalStatsButton.Name = "PersonalStatsButton";
            PersonalStatsButton.Size = new Size(373, 350);
            PersonalStatsButton.TabIndex = 0;
            PersonalStatsButton.Text = "Personal Stats";
            PersonalStatsButton.UseVisualStyleBackColor = true;
            PersonalStatsButton.Click += PersonalStatsButton_Click;
            // 
            // HighestScoresButton
            // 
            HighestScoresButton.Location = new Point(391, 28);
            HighestScoresButton.Name = "HighestScoresButton";
            HighestScoresButton.Size = new Size(397, 350);
            HighestScoresButton.TabIndex = 1;
            HighestScoresButton.Text = "Highest Scores\r\n";
            HighestScoresButton.UseVisualStyleBackColor = true;
            HighestScoresButton.Click += HighestScoresButton_Click;
            // 
            // BackButton
            // 
            BackButton.Location = new Point(12, 396);
            BackButton.Name = "BackButton";
            BackButton.Size = new Size(776, 28);
            BackButton.TabIndex = 2;
            BackButton.Text = "Back";
            BackButton.UseVisualStyleBackColor = true;
            BackButton.Click += BackButton_Click;
            // 
            // StatisticsScreen
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(800, 450);
            Controls.Add(BackButton);
            Controls.Add(HighestScoresButton);
            Controls.Add(PersonalStatsButton);
            Name = "StatisticsScreen";
            Text = "StatisticsScreen";
            Load += StatisticsScreen_Load;
            ResumeLayout(false);
        }

        #endregion

        private Button PersonalStatsButton;
        private Button HighestScoresButton;
        private Button BackButton;
    }
}
