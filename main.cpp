#include<iostream>
#include<fstream>
#include<cstdlib>
#include<windows.h>
#include<sstream>
using namespace std;

class Account{
private:
string AccountNo, Password;
int Balance;

public:
 Account():AccountNo(""), Password(""),Balance(0)
 {

 }

   void setAccountNo(string id)
  {
    AccountNo = id;
  }
  
  void setPassword(string pw)
  {
    Password = pw;
  }

  void setBalance(int balance)
  {
    Balance = balance;
  }
  
  string getAccountNo(){
    return AccountNo;
  }
  
  string getPassword(){
    return Password;
  }

  int getBalance(){
    return Balance;
  }
};

 void openAccount(Account &user){

    system("cls");
    string id,pw;
    cout<<"\tEnter Account no: ";
    cin>>id;
    user.setAccountNo(id);
    cout<<"\tEnter a Strong Password: ";
    cin>>pw;
    user.setPassword(pw);
    user.setBalance(0);

    ofstream outfile("AccountInfo.txt",ios::app);
    if(!outfile){
        cout<<"\tError: File can't Open!"<<endl;
    }

    else{
        outfile<<"\t"<<user.getAccountNo()<<" : "<<user.getPassword()<<" : "<<user.getBalance()<<endl;
        
        cout<<"\tAccount Created Successfully!"<<endl;
    }

     outfile.close();
     Sleep(2000);
    }

int addCash(){
    system("cls");
    string id;
    cout<<"\tEnter Account No: ";
    cin>>id;

    ifstream infile("AccountInfo.txt");
    ofstream outfile("Account_Temp.txt");
    if(!infile || !outfile)
    {
      cout<<"\tError: File can't open!"<<endl;
    }
    string line;
    bool found = false;

    while(getline(infile,line))
    {
      stringstream ss;
      ss<<line;
      string userID,userPW;
      int userBalance;
      char delimeter;

      ss>>userID>>delimeter>>userPW>>delimeter>>userBalance;

      if(id == userID)
      {
        found = true;
        int cash;
        cout<<"\tEnter the amount:";
        cin>>cash;

        int newBalance = userBalance + cash;
        userBalance = newBalance;
        outfile<<"\t"<<userID<<" : "<<userPW<<" : "<<userBalance<<endl;
        cout<<"\tAmount added successfully!"<<endl;
      }
      else{
        outfile<<line<<endl;
      }
    }

    if(!found){
      cout<<"\tEnter Valid Account No."<<endl;
    }

    outfile.close();
    infile.close();
    remove("AccountInfo.txt");
    rename("Account_Temp.txt", "AccountInfo.txt");

    Sleep(5000);

  }

 void withdraw()
 {
  system("cls");
  string id,pw;
  cout<<"\tEnter Account No: ";
  cin>>id;
  cout<<"\tEnter Password:";
  cin>>pw;
  ifstream infile("AccountInfo.txt");
  ofstream outfile("Account_Temp.txt");
  if(!infile || !outfile)
  {
    cout<<"\tError: File Can't Open!"<<endl;
  }
  string line;
  bool found = false;

  while (getline(infile,line))
  {
    stringstream ss;
    ss<<line;
    string userID,userPW;
    int userBalance;
    char delimeter;
    ss>>userID>>delimeter>>userPW>>delimeter>>userBalance;

    if(id == userID && pw == userPW)
    {
      found = true;
      int amount;
      cout<<"\tEnter the amount: ";
      cin>>amount;
      if(amount <= userBalance)
      {
        int newBalance = userBalance - amount;
        userBalance = newBalance;
        outfile<<"\t"<<userID<<" : "<<userPW<<" : "<<userBalance<<endl;

        cout<<"\tAmount Withdraw Successfully"<<endl;
        cout<<"\tRemaining Balance: "<<userBalance<<endl;
      }


      else{
        cout<<"\tInsufficiant Balance!";
        outfile<<"\t"<<userID<<" : "<<userPW<<" : "<<userBalance<<endl;

      }

    }
    else{
      outfile<<line<<endl;
    }
  }
  if(!found){
      cout<<"\tEnter Valid Account No. or Password"<<endl;
    }

   outfile.close();
   infile.close();
   remove("AccountInfo.txt");
   rename("Account_Temp.txt", "AccountInfo.txt");
   Sleep(2000);
}

void check_balance()
{
  system("cls");
  string id,pw;
  cout<<"\tEnter Account No: ";
  cin>>id;
  cout<<"\tEnter Password:";
  cin>>pw;
  ifstream infile("AccountInfo.txt");
  if(!infile)
  {
    cout<<"\tError: File Can't Open!"<<endl;
  }
  string line;
  bool found = false;

  while (getline(infile,line))
  {
    stringstream ss;
    ss<<line;
    string userID,userPW;
    int userBalance;
    char delimeter;
    ss>>userID>>delimeter>>userPW>>delimeter>>userBalance;

    if(id == userID && pw == userPW)
    {
      found = true;
      cout<<"\tYour Account Balance is: "<<userBalance<<endl;
    }
  }


 if(!found){
   cout<<"\tEnter Valid Account No. or Password"<<endl;
  }

  infile.close();
  Sleep(2000);
}
    


  int main(){
    Account user;

    bool exit = false;
    while(!exit){
    system("cls");
    int choice;
    cout<<"\tWelcome To Bank Account Management System"<<endl;
    cout<<"\t*******************************************"<<endl;
    cout<<"\t1.Open New Account."<<endl; 
    cout<<"\t2.Add Cash."<<endl; 
    cout<<"\t3.Withdraw Cash."<<endl; 
    cout<<"\t4.Check Balance."<<endl; 
    cout<<"\t5.Exit."<<endl;
    cout<<"\tEnter your choice:";
    cin>>choice; 

    if(choice == 1){
        openAccount(user);
    }
    else if(choice == 2){
      addCash();
    }

    else if(choice == 3){
      withdraw();
    }
    else if(choice == 4){
     check_balance();
    }

    else if(choice == 5)
    {
      system("cls");
      exit = true;
      cout<<"\t****************Thankyou for coming*****************"<<endl;
      Sleep(2000);
    }

    else{
      cout<<"\tPlease enter valid choice!";
    }

    Sleep(3000);

  }
}





    

