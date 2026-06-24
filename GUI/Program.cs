using GUI.Forms;
using GUI.NetWork;

namespace GUI
{
    internal static class Program
    {
        /// <summary>
        ///  The main entry point for the application.
        /// </summary>
        [STAThread]
        // func starts the application
        static void Main()
        {
            ApplicationConfiguration.Initialize();
            Connector connector = new Connector();
            connector.Connect("127.0.0.1", 6767);
            PrevScreen prevscreen = new PrevScreen();
            prevscreen.connector = connector;
            Application.Run(prevscreen);
        }
    }
}
