#include "LoginRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "MenuRequestHandler.h"


// func keeps factory before user logs in
LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& req) : m_handlerFactory(req)
{

}

// func checks if request is login or signup
bool LoginRequestHandler::isRequestRelevent(RequestInfo request)
{
    if (request.id == LOGIN || request.id == SIGNUP)
        return true;
    return false;
}

// func routes login screen requests
RequestResult LoginRequestHandler::handleRequest(RequestInfo request)
{
    // response holder thing
    RequestResult req;
    // 1 means login
    if (request.id == 1)
    {
        req = login(request);
        return req;
    }
    // 2 means signup
    else if (request.id == 2)
    {
        req = signup(request);
        return req;
    }

    // bad code gets error packet
    ErrorResponse res;
    res.message = "Error:Not Login Or Signup";
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    req.newHandler = this;
    return req;
}

// func deserializes login and moves user to menu
RequestResult LoginRequestHandler::login(RequestInfo request)
{
    RequestResult req;
    // json to login data
    LoginRequest log = JsonRequestPacketDeserializer::deserializeLoginRequest(request.buffer);

    std::cout << "Username:" << log.username << std::endl;
    std::cout << "Password:" << log.password << std::endl;
    LoginResponse res;

    try{
        res = m_handlerFactory.getLoginManager().login(log.username, log.password);
    }
    catch(const std::exception& e)
    {
        ErrorResponse res;
        res.message = e.what();
        req.response = JsonResponsePacketSerializer::serializeResponse(res);
        req.newHandler =  nullptr;
        return req;
    }
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    // login ok so make menu handler
    MenuRequestHandler* menu = m_handlerFactory.createMenuRequestHandler();
    menu->setUser(log.username);
    req.newHandler = menu;
    return req;
}

// func deserializes signup and creates new user
RequestResult LoginRequestHandler::signup(RequestInfo request)
{
    RequestResult req;
    // json to signup data
    SignupRequest sign = JsonRequestPacketDeserializer::deserializeSignupRequest(request.buffer);

    std::cout << "Username:" << sign.username << std::endl;
    std::cout << "Password:" << sign.password << std::endl;
    std::cout << "Email:" << sign.email << std::endl;
    std::cout << "Address:" << sign.address << std::endl;
    std::cout << "Phone:" << sign.phone << std::endl;
    std::cout << "DateOfBirth:" << sign.dateofbirth << std::endl;

    SignupResponse res;
    try{
        res = m_handlerFactory.getLoginManager().signup(sign.username, sign.password, sign.email, sign.address, sign.phone, sign.dateofbirth);
    }
    catch (const std::exception& e) {

        ErrorResponse res;
        res.message = e.what();
        req.response = JsonResponsePacketSerializer::serializeResponse(res);
        req.newHandler = nullptr;
        return req;
    }
    req.response = JsonResponsePacketSerializer::serializeResponse(res);
    MenuRequestHandler* menu = m_handlerFactory.createMenuRequestHandler();
    menu->setUser(sign.username);
    req.newHandler = menu;
    return req;
}
