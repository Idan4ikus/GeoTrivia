#include "LoginManager.h"
#include <regex>
#include <algorithm>

// func keeps database pointer for login actions
LoginManager::LoginManager(IDataBase* data):m_database(data)
{

}
// func signs up a new user after validation
SignupResponse LoginManager::signup(std::string username, std::string password, std::string email, std::string address, std::string phone, std::string dateofbirth)
{
    // make answer for signup
    SignupResponse res;
    // column name to user value map
    std::map<std::string, std::string> Params;
    std::cout << "Zashol" << std::endl;
    // run all signup validation before saving user
    // if all checks pass then save user
    if (checkPassword(password) && checkEmail(email) && checkAddress(address) && checkPhone(phone) && checkDateOfBirth(dateofbirth))
    {
        // database insert uses column names as map keys
        Params.insert({ "Username",username });
        Params.insert({ "Password",password });
        Params.insert({ "Email", email });
        Params.insert({ "Address", address });
        Params.insert({ "Phone", phone });
        Params.insert({ "DateOfBirth", dateofbirth });
        int result = m_database->AddNewUser(Params);
        res.status = static_cast<unsigned int>(result);

    }
    else
        res.status = static_cast<unsigned int>( - 1);
    std::cout <<"The Result:" << res.status << std::endl;
    return res;
}


// func checks username and password and logs user in
LoginResponse LoginManager::login(std::string username, std::string password)
{
    // login answer starts here
    enum AnswewrCodes ans;
    LoginResponse res;
    // first check if the username exists
    int usercheck = m_database->doesUserExit(username);
    if (usercheck == 1)
    {
        // then check if password belongs to this username
        int match = m_database->doesPasswordMatch(username, password);
        if (match == 1)
        {
            // tiny logged user object for list check
            LoggedUser usr(username);
            // do not allow same user to login twice
            if (std::find(m_loggedUsers.begin(), m_loggedUsers.end(), usr) == m_loggedUsers.end())
            {
                ans = SUCSSED;
                m_loggedUsers.push_back(usr);
            }
            else
            {
                ans = FAILED;
                throw MyException("User already Logged!");
            }
        }
        else
        {
            ans = FAILED;
            throw MyException("Password does not match!");
        }
    }
    else
    {
        ans = FAILED;
        throw MyException("User does not exit!");
    }
    res.status = ans;
    return res;
}

// func finds logged user by username
LoggedUser* LoginManager::getUser(std::string username)
{
    // search online users one by one
    for (auto& usr : m_loggedUsers)
    {
        if (usr.getUserName() == username)
            return &usr;
    }
    return nullptr;
}


// func removes user from logged users
void LoginManager::logout(std::string username)
{
    LoggedUser rem(username);
    // find user in online list then erase
    auto it = std::find(m_loggedUsers.begin(), m_loggedUsers.end(), rem);
    if (it != m_loggedUsers.end()) {
        m_loggedUsers.erase(it);
    }
}



// func checks password strength with regex
bool LoginManager::checkPassword(std::string password)
{
    // password needs lowercase, uppercase, digit, special char, and 8 chars minimum
    static const std::regex pattern(R"(^(?=.*[a-z])(?=.*[A-Z])(?=.*\d)(?=.*[@$!%*?&^#])[A-Za-z\d@$!%*?&^#]{8,}$)",std::regex::ECMAScript);
    if (!std::regex_match(password, pattern))
        throw MyException("Error:With Password");
    return std::regex_match(password, pattern);
}

// func checks email format with regex
bool LoginManager::checkEmail(std::string email)
{
    // email needs name, @, domain, and dot part
    const std::regex pattern(R"(^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+$)");
    if (!std::regex_match(email, pattern))
        throw MyException("Error:With Email");
    return std::regex_match(email, pattern);
}

// func checks optional address format with regex
bool LoginManager::checkAddress(std::string address)
{
    // empty address is allowed
    if (address == "")
        return true;
    else
    {
        // address format is city,number,street
        const std::regex pattern(R"(^[A-Za-z]{2,},[0-9]{1,},[A-Za-z]{2,}$)");
        if (!std::regex_match(address, pattern))
            throw MyException("Error:With Address");
        return std::regex_match(address, pattern);
    }
}

// func checks optional phone number with regex
bool LoginManager::checkPhone(std::string phone)
{
    // empty phone is allowed
    if(phone == "")
        return true;
    else
    {
        // phone must start with 0 and have 10 digits
        const std::regex pattern(R"(^0\d{9}$)");
        if (!std::regex_match(phone, pattern))
            throw MyException("Error:With Phone");
        return std::regex_match(phone, pattern);
    }
}

// func checks optional date of birth with regex
bool LoginManager::checkDateOfBirth(std::string dateofbirth)
{
    // empty date of birth is allowed
    if(dateofbirth == "")
     return true;
    else
    {
        // date format is dd.mm.yyyy or dd/mm/yyyy
        const std::regex pattern(R"(^\d{2}[./]\d{2}[./]\d{4}$)");
        if (!std::regex_match(dateofbirth, pattern))
            throw MyException("Error:With Date Of Birth");
        return std::regex_match(dateofbirth, pattern);
    }
}
