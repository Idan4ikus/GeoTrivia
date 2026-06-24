#include <iostream>
#define EXIT "exit"
#include "Communicator.h"
#include "WSAInitializer.h"
#include "Server.h"

// func starts the server program
int main()
{
    try
    {
        // socket thing must exist before server starts
        WSAInitializer ws;
        // make server box
        Server com;
        // go wait for clients now
        com.run();
    }
    catch (const std::exception& e)
    {
        // print crash text if server startup failed
        std::cout << e.what() << std::endl;
    }


}
