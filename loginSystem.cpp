#include <iostream>
#include <string>
#include <fstream>
#include <cstdio>
using namespace std;

//======================USER CLASS TO GET USERNAME AND PASSWORD FROM USER============================================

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
        void changePassword();
};

//------------------------------------------TO CHECK DUPLICATE USERNAME------------------------------------------------------------

bool User::isDuplicate() {
    ifstream fin("users.txt");

    if(!fin){
    return false;
    }

    string u, p;

    while(fin >> u >> p) {
        if(u == username){
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}

void User::registerUser() {                       //NEW USER REGISTRATION-----------
//------------------------------------Loop to check duplicate username and register new user----------------------------
    while(true) {

        cout << "ENTER THE USERNAME(4-22 CHARACTERS): ";
        cin >> username;

        if(username.size()<4 || username.size()>22){
            cout<<"USERNAME MUST CONTAIN 4 TO 22 CHARACTERS.\n";
            continue;
        }

        if(isDuplicate()) {
            cout << "USERNAME ALREADY EXISTS...!!!\n";
            continue;
        }
        else {
            break;
        }
    }
//--------------------------------------Loop to check password length-----------------------------------------------------
    while(true){
        cout << "ENTER THE PASSWORD(min 6 character): ";
        cin >> password;

        if(password.size()<6){
            cout<<"ENTER AT LEAST 6 CHARACTERS...!!!\n";
        }
        else{
            break;
        }
    }

    ofstream fout("users.txt",ios::app);                  //FILE TO SAVE USER DATA----------------------
    fout<<username<<" "<<password<<endl;
    fout.close();

    cout<<"REGISTRATION SUCCESSFUL\n";
}

//----------------------------------------USER LOGIN--------------------------------------

bool User::login(){
    string enteredUser;
    string enteredPass;

    cout<<"ENTER USERNAME: ";
    cin>>enteredUser;

    cout<<"ENTER PASSWORD: ";
    cin>>enteredPass;

    ifstream fin("users.txt");
    string u,p;

    if(!fin){
    cout<<"NO USERS REGISTERED YET\n";
    return false;
    }

    while(fin>>u>>p){
        if(u==enteredUser && p==enteredPass){                         //CHECK IF THE USER EXIST------------------------------------------

            cout<<"LOGIN SUCCESSFUL\n";
            fin.close();
            return true;
        }
    }
    fin.close();

    cout<<"INVALID USERNAME OR PASSWORD\n";
    return false;
}

//-----------------------------------TO CHANGE PASSWORD FOR USERNAMES-------------------------------------------

void User::changePassword(){

    string enteredUser;
    string oldPswrd;
    string newPswrd;

    cout<<"ENTER USERNAME: ";
    cin>>enteredUser;

    cout<<"ENTER CURRENT PASSWORD: ";
    cin>>oldPswrd;

    ifstream fin("users.txt");

    if(!fin){
        cout<<"NO USERS REGISTERED YET...!!!\n";
        return;
    }

    ofstream fout("temp.txt");                               //TEMPORARY DATA RE-WRITING FILE

    string u,p;
    bool found = false;

    while(fin >> u >> p){

//-----------------------------IF THE USER TRY TO SET THE OLD PASSWORD WHILE CHANGING PASSWORD IT'LL NOT BE POSSIBLE--------------------------------

        if(u == enteredUser && p == oldPswrd){

            found = true;

            do{
                cout<<"ENTER NEW PASSWORD (MIN 6 CHARACTERS): ";
                cin>>newPswrd;

                if(newPswrd.size() < 6)
                    cout<<"PASSWORD TOO SHORT...!!!\n";
                
                if(newPswrd==oldPswrd)
                    cout<<"NEW PASSWORD CANNOT BE SAME AS OLD PASSWORD\n";

            }while(newPswrd.size() < 6 || newPswrd==oldPswrd);

            fout << u << " " << newPswrd << endl;
        }
        else{
            fout << u << " " << p << endl;
        }
    }

    fin.close();
    fout.close();

    if(found){

        remove("users.txt");
        rename("temp.txt","users.txt");                       

        cout<<"PASSWORD CHANGED SUCCESSFULLY\n";
    }
    else{

        remove("temp.txt");

        cout<<"INVALID USERNAME OR PASSWORD\n";
    }
}


int main(){
    User u;
    int choice;

    do{
        
        int choice;

        while (true) {
            cout<<"\n==================MENU=======================";
            cout<<"\n1. REGISTER\n2. LOGIN\n3. CHANGE PASSWORD\n4. EXIT";
            cout<<"\n=============================================\n";
            cout << "Enter your choice: ";
            cin >> choice;
            
            if (cin.fail() || choice < 1 || choice > 4) {
                cout << "Invalid choice. Please enter 1, 2, 3 or 4.\n";
                
                cin.clear();
                cin.ignore(10000, '\n');
            }
            
            else {
                break;  // valid input
            }
        }

        switch(choice){
            case 1: u.registerUser();
                break;
            case 2: {
                bool success = false;

                for(int i = 1; i <= 3; i++) {                                //USER HAVE 3 ATTEMPTS TO LOGIN---------------------------

                    if(u.login()) {
                        success = true;
                        break;
                    }
                if(i<3)
                    cout << "ATTEMPTS LEFT: " << 3 - i << endl;
                }

                if(!success) {
                    cout << "MAXIMUM LOGIN ATTEMPTS REACHED\n";
                }

                break;
            }
            case 3: u.changePassword();
                    break;
            case 4: cout<<"THANK YOU ^_^\n";
                break;
            default: cout<<"INVALID CHOICE...!!!\n";
        }
    }while(choice!=4);

    return 0;
}
