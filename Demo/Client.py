import socket
import json

IP = '127.0.0.1'
PORT = 6767



#1-Login
#2-SignUp
def main():
    menu()

def binTheJson(msg_type, json_obj):
    json_string = json.dumps(json_obj)
    json_bytes = json_string.encode("utf-8")

    code_bytes = msg_type.to_bytes(1, byteorder='big')
    length_bytes = len(json_bytes).to_bytes(4, byteorder='big')

    packet = code_bytes + length_bytes + json_bytes
    return packet

def menu():
    while True:
        print("0-Login\n1-SignUp")
        
        choice = input("Enter your choice (1-3): ")
        if choice == '0':
            Login()
        elif choice == '1':
            SigUp()
def Login():
      username = input("Enter Username: ")
      password = input("Enter Password:")
      login = {"username": username, "password": password}
      packet = binTheJson(1, login)
      print(packet)
      SendAndRecive(packet)  
def SigUp():
        username = input("Enter Username: ")
        password = input("Enter Password:")
        email = input("Enter Email:")
        address = input("Enter Address:")
        phone = input("Enter Phone:")
        dateofbirth = input("Enter Date Of Birth:")
        signup = {"username": username, "password": password,"email":email,"address":address,"phone":phone,"dateofbirth":dateofbirth}
        packet = binTheJson(2, signup)
        print(packet)
        SendAndRecive(packet) 
def SendAndRecive(packet):
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as client_socket:
        try:
            client_socket.connect((IP, PORT))
            print(f"connected to server at {IP}:{PORT}")

            client_socket.sendall(packet)
            data = client_socket.recv(1024).decode('utf-8')
            print(f"received from server: {data}")
            # data = client_socket.recv(1024).decode('utf-8')
            # print(f"received from server: {data}")

        except ConnectionRefusedError:
            print("The connection to the server was refused. Make sure the server is running.")
        except Exception as e:
            print(f"An error occurred: {e}")
            
if __name__ == '__main__':
    main()