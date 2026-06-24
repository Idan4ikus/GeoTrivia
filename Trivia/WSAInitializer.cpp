#include "WSAInitializer.h"
#include <exception>



// func starts Windows socket system
WSAInitializer::WSAInitializer()
{
	// windows socket startup data thing
	WSADATA wsa_data = { };
	// if this fails sockets wont work
	if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) 
		throw std::exception("WSAStartup Failed");
}

// func cleans Windows socket system
WSAInitializer::~WSAInitializer()
{
	// Q: why is this try necessary ?
	// A: to avoid throwing exceptions in d-tors !
	// if we do throw think what will happened in regular exception, our object 
	// will be destroyed because an exception occurred and then the d-tor will be 
	// called and if we throw now there is no one to handle the exception because 
	// we are already in the flow of exception handling !! (inception...)
	// please read more about exception handling and why it's forbidden to throw
	// exception from the destructor.
	try
	{
		// clean winsock when program is done
		WSACleanup();
	}
	catch (...) {}
}
