namespace GUI.Forms
{
    partial class HomeScreen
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
            StatisticsButton = new Button();
            RoomsButton = new Button();
            NameLabel = new Label();
            SuspendLayout();
            // 
            // StatisticsButton
            // 
            StatisticsButton.Location = new Point(132, 157);
            StatisticsButton.Margin = new Padding(2, 2, 2, 2);
            StatisticsButton.Name = "StatisticsButton";
            StatisticsButton.Size = new Size(263, 53);
            StatisticsButton.TabIndex = 2;
            StatisticsButton.Text = "Statistics\r\n";
            StatisticsButton.UseVisualStyleBackColor = true;
            StatisticsButton.Click += StatisticsButton_Click;
            // 
            // RoomsButton
            // 
            RoomsButton.Location = new Point(132, 89);
            RoomsButton.Margin = new Padding(2, 2, 2, 2);
            RoomsButton.Name = "RoomsButton";
            RoomsButton.Size = new Size(263, 55);
            RoomsButton.TabIndex = 1;
            RoomsButton.Text = "Rooms\r\n";
            RoomsButton.UseVisualStyleBackColor = true;
            RoomsButton.Click += RoomsButton_Click;
            // 
            // NameLabel
            // 
            NameLabel.AutoSize = true;
            NameLabel.Location = new Point(218, 72);
            NameLabel.Margin = new Padding(2, 0, 2, 0);
            NameLabel.Name = "NameLabel";
            NameLabel.Size = new Size(38, 15);
            NameLabel.TabIndex = 3;
            NameLabel.Text = "label1";
            // 
            // HomeScreen
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(560, 270);
            Controls.Add(NameLabel);
            Controls.Add(StatisticsButton);
            Controls.Add(RoomsButton);
            Margin = new Padding(2, 2, 2, 2);
            Name = "HomeScreen";
            Text = "HomeScreen";
            Load += HomeScreen_Load;
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private Button StatisticsButton;
        private Button RoomsButton;
        private Label NameLabel;
    }
}