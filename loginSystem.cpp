#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class User{
    private:
        string username;
        string password;
    public:
        User(){}
        User(string username,string password){
            this->username=username;
            this->password=password;
        }
        void registerUser();
        bool login();
        bool isDuplicate();
};

bool User::isDuplicate() {
    ifstream fin("users.txt");

    string u, p;

    while(fin >> u >> p) {
        if(u == username)
            return true;
    }

    fin.close();
    return false;
}

void User::registerUser() {
//==============Loop to check duplicate username and register new user============================
    while(true) {
        cout << "ENTER THE USERNAME: ";
        cin >> username;

        if(isDuplicate()) {
            cout << "USERNAME ALREADY EXISTS...!!!\n";
        }
        else if(username.empty()){
            cout<<"ENTER A VALID USERNAME...!!!\n";
        }
        else {
            break;
        }
    }
//================Loop to check password length====================================================
    while(true){
        cout << "ENTER THE PASSWORD(min 6 character): ";
        cin >> password;

        if(password.size()<6){
            cout<<"ENTER AT LEAST 6 CHARACTERS...!!!\n";
        }
        else if(password.empty()){
            cout<<"ENTER A VALID PASSWORD...!!!";
        }
        else{
            break;
        }
    }

    ofstream fout("users.txt",ios::app);
    fout<<username<<" "<<password<<endl;
    fout.close();

    cout<<"REGISTRATION SUCCESSFUL\n";
}

bool User::login(){
    string enteredUser;
    string enteredPass;

    cout<<"ENTER USERNAME: ";
    cin>>enteredUser;

    cout<<"ENTER PASSWORD: ";
    cin>>enteredPass;

    ifstream fin("users.txt");
    string u,p;

    while(fin>>u>>p){
        if(u==enteredUser && p==enteredPass){

            cout<<"LOGIN SUCCESSFUL\n";
            fin.close();
            return true;
        }
    }
    fin.close();

    cout<<"INVALID USERNAME OR PASSWORD\n";
    return false;
}


int main(){
    User u;
    int choice;

    do{
        cout<<"\n==================MENU=======================";
        cout<<"\n1. REGISTER\n2. LOGIN\n3.EXIT";
        cout<<"\n==================MENU=======================\n";
        cout<<"ENTER CHOICE:";
        cin>>choice;

        switch(choice){
            case 1: u.registerUser();
                break;
            case 2: u.login();
                break;
            case 3: cout<<"THANK YOU ^_^\n";
                break;
            default: cout<<"INVALID CHOICE...!!!\n";
        }
    }while(choice!=3);

    return 0;
}
