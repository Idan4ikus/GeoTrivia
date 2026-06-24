using GUI.NetWork;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;


namespace GUI.Forms
{
    public partial class GameScreen : Form
    {
        public Connector connector { get; set; }
        public string username { get; set; }
        public int numberOfQuestions { get; set; }
        public int timePerQuestion { get; set; }

        private List<Button> answerButtons = new List<Button>();
        private System.Windows.Forms.Timer nextQuestionTimer = new System.Windows.Forms.Timer();
        private System.Windows.Forms.Timer resultsTimer = new System.Windows.Forms.Timer();
        private System.Windows.Forms.Timer questionTimer = new System.Windows.Forms.Timer();
        private int currentQuestionNumber = 0;
        private int questionTimeLeft = 0;
        private int selectedAnswerId = -1;
        private bool answerSubmitted = false;
        private bool openedRoomsScreen = false;

        // func creates GameScreen screen object
        public GameScreen()
        {
            InitializeComponent();
        }

        // func loads screen and subscribes events
        private void GameScreen_Load(object sender, EventArgs e)
        {
            // put answer buttons in one list
            answerButtons.Add(AnswerButton0);
            answerButtons.Add(AnswerButton1);
            answerButtons.Add(AnswerButton2);
            answerButtons.Add(AnswerButton3);

            // tiny wait so user sees color before next question
            nextQuestionTimer.Interval = 900;
            nextQuestionTimer.Tick += NextQuestionTimer_Tick;

            resultsTimer.Interval = 1500;
            resultsTimer.Tick += ResultsTimer_Tick;

            questionTimer.Interval = 1000;
            questionTimer.Tick += QuestionTimer_Tick;

            connector.GameQuestionReceived += OnGameQuestionReceived;
            connector.SubmitAnswerReceived += OnSubmitAnswerReceived;
            connector.GameResultsReceived += OnGameResultsReceived;
            connector.LeaveGameReceived += OnLeaveGameReceived;

            ResultsList.Visible = false;
            BackToRoomsButton.Visible = false;
            RequestNextQuestion();
        }

        // func asks server for next question
        private void RequestNextQuestion()
        {
            // reset state before asking server for the next question
            questionTimer.Stop();
            currentQuestionNumber++;
            selectedAnswerId = -1;
            answerSubmitted = false;
            StatusLabel.Text = "";
            TimeLeftLabel.Text = "";
            ResultsList.Visible = false;
            BackToRoomsButton.Visible = false;
            ResetAnswerButtons();

            if (numberOfQuestions > 0)
            {
                QuestionCounterLabel.Text = "Question " + currentQuestionNumber + " / " + numberOfQuestions;
            }
            else
            {
                QuestionCounterLabel.Text = "Question " + currentQuestionNumber;
            }

            connector.GetQuestion();
        }

        // func handles OnGameQuestionReceived
        private void OnGameQuestionReceived(GameQuestion question)
        {
            BeginInvoke(new Action(() =>
            {
                // status 0 means server has no more questions for this user
                if (question.status != 1)
                {
                    StartResultsPolling();
                    return;
                }

                QuestionTextLabel.Text = question.question;
                StartQuestionTimer();

                int i = 0;
                // fill answer buttons from the server answer list
                while (i < answerButtons.Count)
                {
                    Button button = answerButtons[i];
                    if (i < question.answers.Count)
                    {
                        button.Text = question.answers[i].answerText;
                        button.Tag = question.answers[i].answerId;
                        button.Visible = true;
                        button.Enabled = true;
                    }
                    else
                    {
                        button.Text = "";
                        button.Tag = -1;
                        button.Visible = false;
                        button.Enabled = false;
                    }

                    i++;
                }
            }));
        }

        // func submits selected answer button to server
        private void AnswerButton_Click(object sender, EventArgs e)
        {
            if (answerSubmitted == true)
            {
                return;
            }

            Button button = sender as Button;
            if (button == null || button.Tag == null)
            {
                return;
            }

            // tag stores answer id from server
            selectedAnswerId = (int)button.Tag;
            answerSubmitted = true;
            questionTimer.Stop();
            SetAnswerButtonsEnabled(false);
            StatusLabel.Text = "Answer sent";
            connector.SubmitAnswer(selectedAnswerId);
        }

        // func handles OnSubmitAnswerReceived
        private void OnSubmitAnswerReceived(SubmitAnswerResult result)
        {
            BeginInvoke(new Action(() =>
            {
                questionTimer.Stop();
                // if submit failed, go check whether results are ready
                if (result.status != 1)
                {
                    StatusLabel.Text = "No more questions";
                    StartResultsPolling();
                    return;
                }

                HighlightAnswers(result.correctAnswerId);

                // after last question, stop asking questions and wait for results
                if (numberOfQuestions > 0 && currentQuestionNumber >= numberOfQuestions)
                {
                    StatusLabel.Text = "Waiting for results";
                    nextQuestionTimer.Stop();
                    StartResultsPolling();
                }
                else
                {
                    StatusLabel.Text = "Next question";
                    nextQuestionTimer.Start();
                }
            }));
        }

        // func colors correct and selected answers
        private void HighlightAnswers(int correctAnswerId)
        {
            int i = 0;
            // walk buttons and paint them
            while (i < answerButtons.Count)
            {
                Button button = answerButtons[i];
                if (button.Tag != null && (int)button.Tag == correctAnswerId)
                {
                    button.BackColor = Color.LightGreen;
                }
                else if (button.Tag != null && (int)button.Tag == selectedAnswerId)
                {
                    button.BackColor = Color.LightCoral;
                }

                i++;
            }
        }

        // func starts asking server for game results
        private void StartResultsPolling()
        {
            questionTimer.Stop();
            QuestionTextLabel.Text = "Game finished";
            TimeLeftLabel.Text = "";
            SetAnswerButtonsEnabled(false);
            StatusLabel.Text = "Waiting for all players to finish";
            resultsTimer.Start();
            connector.GetGameResults();
        }

        // func handles OnGameResultsReceived
        private void OnGameResultsReceived(GameResultsResponse response)
        {
            BeginInvoke(new Action(() =>
            {
                if (response.status != 1)
                {
                    StatusLabel.Text = "Waiting for all players to finish";
                    return;
                }

                resultsTimer.Stop();
                ShowResults(response.results);
            }));
        }

        // func displays final game results
        private void ShowResults(List<PlayerGameResult> results)
        {
            ResultsList.Items.Clear();
            int i = 0;
            while (i < results.Count)
            {
                PlayerGameResult result = results[i];
                string line = result.username + " | Correct: " + result.correctAnswerCount + " | Wrong: " + result.wrongAnswerCount;
                ResultsList.Items.Add(line);
                i++;
            }

            ResultsList.Visible = true;
            BackToRoomsButton.Visible = true;
            BackToRoomsButton.Enabled = true;
            LeaveGameButton.Enabled = true;
            QuestionCounterLabel.Text = "Results";
            QuestionTextLabel.Text = "Game results";
            TimeLeftLabel.Text = "";
            StatusLabel.Text = GetWinnerText(results);
        }

        // func creates winner text from results
        private string GetWinnerText(List<PlayerGameResult> results)
        {
            if (results.Count == 0)
            {
                return "No results";
            }

            int bestScore = -1;
            string winners = "";

            int i = 0;
            // highest correct answer count wins
            while (i < results.Count)
            {
                PlayerGameResult result = results[i];

                if (result.correctAnswerCount > bestScore)
                {
                    bestScore = result.correctAnswerCount;
                    winners = result.username;
                }
                else if (result.correctAnswerCount == bestScore)
                {
                    winners = winners + ", " + result.username;
                }

                i++;
            }

            return "Winner: " + winners + " | Correct answers: " + bestScore;
        }

        // func resets answer buttons before next question
        private void ResetAnswerButtons()
        {
            int i = 0;
            while (i < answerButtons.Count)
            {
                answerButtons[i].BackColor = SystemColors.Control;
                answerButtons[i].Enabled = false;
                answerButtons[i].Visible = true;
                answerButtons[i].Text = "";
                answerButtons[i].Tag = -1;
                i++;
            }
        }

        // func enables or disables visible answer buttons
        private void SetAnswerButtonsEnabled(bool enabled)
        {
            int i = 0;
            while (i < answerButtons.Count)
            {
                if (answerButtons[i].Visible == true)
                {
                    answerButtons[i].Enabled = enabled;
                }
                i++;
            }
        }

        // func waits shortly and then asks next question
        private void NextQuestionTimer_Tick(object sender, EventArgs e)
        {
            nextQuestionTimer.Stop();
            RequestNextQuestion();
        }

        // func polls server for finished game results
        private void ResultsTimer_Tick(object sender, EventArgs e)
        {
            connector.GetGameResults();
        }

        // func starts countdown for current question
        private void StartQuestionTimer()
        {
            questionTimer.Stop();
            if (timePerQuestion <= 0)
            {
                TimeLeftLabel.Text = "";
                return;
            }

            questionTimeLeft = timePerQuestion;
            TimeLeftLabel.Text = "Time: " + questionTimeLeft;
            questionTimer.Start();
        }

        // func moves time down and sends empty answer when time ends
        private void QuestionTimer_Tick(object sender, EventArgs e)
        {
            questionTimeLeft--;
            TimeLeftLabel.Text = "Time: " + questionTimeLeft;

            if (questionTimeLeft <= 0)
            {
                questionTimer.Stop();
                SubmitTimeoutAnswer();
            }
        }

        // func submits wrong answer when player did not click
        private void SubmitTimeoutAnswer()
        {
            if (answerSubmitted == true)
            {
                return;
            }

            answerSubmitted = true;
            selectedAnswerId = -1;
            SetAnswerButtonsEnabled(false);
            StatusLabel.Text = "Time is up";
            connector.SubmitAnswer(9999);
        }

        // func leaves current game and asks server to update state
        private void LeaveGameButton_Click(object sender, EventArgs e)
        {
            LeaveGameButton.Enabled = false;
            BackToRoomsButton.Enabled = false;
            questionTimer.Stop();
            connector.LeaveGame();
        }

        // func goes back to rooms after results screen
        private void BackToRoomsButton_Click(object sender, EventArgs e)
        {
            LeaveGameButton_Click(sender, e);
        }

        // func handles OnLeaveGameReceived
        private void OnLeaveGameReceived(Answer answer)
        {
            BeginInvoke(new Action(() =>
            {
                OpenRoomsScreen();
            }));
        }

        // func opens rooms screen and hides current screen
        private void OpenRoomsScreen()
        {
            if (openedRoomsScreen == true)
            {
                return;
            }

            openedRoomsScreen = true;
            UnsubscribeEvents();
            nextQuestionTimer.Stop();
            resultsTimer.Stop();
            questionTimer.Stop();

            RoomsScreen rooms = new RoomsScreen();
            rooms.connector = connector;
            rooms.username = username;
            rooms.Show();
            this.Hide();
        }

        // func cleans events when screen closes
        private void GameScreen_FormClosed(object sender, FormClosedEventArgs e)
        {
            UnsubscribeEvents();
            nextQuestionTimer.Dispose();
            resultsTimer.Dispose();
            questionTimer.Dispose();
        }

        // func removes connector event handlers
        private void UnsubscribeEvents()
        {
            if (connector == null)
            {
                return;
            }

            connector.GameQuestionReceived -= OnGameQuestionReceived;
            connector.SubmitAnswerReceived -= OnSubmitAnswerReceived;
            connector.GameResultsReceived -= OnGameResultsReceived;
            connector.LeaveGameReceived -= OnLeaveGameReceived;
        }
    }
}
