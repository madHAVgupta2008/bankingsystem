#include<iostream>
#include<fstream>
#include<cstring>
#include<cstdlib>
#include<ctime>
using namespace std;

class mgbank_user
{
    char name[20],phone_no[11],city[10],pincode[10];
    int age,account_balance;
    char user_name[20];
    char password[20];
    char transaction_pin[6];
    int emi_start_month,emi_start_year,loan_tenure,loan_amount,emi_amount,emi_status;
    public:
    void create_account_user();
    void display_account_user();
    void user_loan(int a);
    void login_account_user();
    void user_transaction_history(char* na);
    void user_emitracker(int a);
    friend class mgbank_employee;
};
class mgbank_employee
{
    char name[20],phone_no[11],city[10],pincode[10];
    int age;
    char user_name[20];
    char password[20];
    public:
    void login_account_employee();
    void create_account_employee();
};
class transaction
{
    char name[20];
    int amt;
    int final_bank_account;
    friend class mgbank_user;
};
    void mgbank_user:: create_account_user()
    {
        mgbank_user user;
        ofstream fileuser("USER.DAT",ios::binary|ios::app);
        cout<<"ENTER YOUR NAME - ";
        cin.getline(user.name,20);
        cout<<"ENTER PHONE NUMBER - ";
        cin>>user.phone_no;
        cout<<"ENTER Y0UR CITY NAME - ";
        cin>>user.city;
        cout<<"ENTER PIN CODE - ";
        cin>>user.pincode;
        cout<<"ENTER YOUR AGE - ";
        cin>>user.age;
        system("cls");
        cout<<"ENTER A USERNAME(DO NOT USE SPACES) - ";
        cin>>user.user_name;
        cout<<"CREATE A STRONG PASSWORD(DO NOT USE SPACES) - ";
        cin>>user.password;
        string ss = user.user_name;
        cout<<"CREATE A 5 DIGIT TRANSACTION PIN - ";
        cin>>user.transaction_pin;
        user.account_balance = 1000;
        user.emi_status = 0;
        fileuser.write((char*)&user,sizeof(user));
        fileuser.close();
        cout<<"YOUR ACCOUNT IS SUCESSFULLY CREATED!!!";
    }
    void mgbank_employee::create_account_employee()
    {
        mgbank_employee emp;
        ofstream fileemp("EMP.DAT",ios::binary|ios::app);
        cout<<"ENTER YOUR NAME - ";
        cin.getline(emp.name,20);
        cout<<"ENTER PHONE NUMBER - ";
        cin>>emp.phone_no;
        cout<<"ENTER Y0UR CITY NAME - ";
        cin>>emp.city;
        cout<<"ENTER PIN CODE - ";
        cin>>emp.pincode;
        cout<<"ENTER YOUR AGE - ";
        cin>>emp.age;
        system("cls");
        cout<<"ENTER A USERNAME(DO NOT USE SPACES) - ";
        cin>>emp.user_name;
        cout<<"CREATE A STRONG PASSWORD(DO NOT USE SPACES) - ";
        cin>>emp.password;
        fileemp.write((char*)&emp,sizeof(emp));
        fileemp.close();
        cout<<"YOUR ACCOUNT IS SUCESSFULLY CREATED!!!";
    }
    void mgbank_employee:: login_account_employee()
    {
        mgbank_employee emp;   mgbank_user user;
        char username[20],password[20];
        int choice=1,n,choice1=1,n1,rec_emp=0;
        cout<<"ENTER YOUR USERNAME ";
        cin>>username;
        cout<<"ENTER YOUR PASSWORD ";
        cin>>password;
        system("cls");
        fstream fileemp("EMP.DAT",ios::in|ios::out|ios::binary);
        ifstream fileuser("USER.DAT",ios::binary|ios::in);
        while(fileemp.read((char*)&emp,sizeof(emp)))
        {
            if(strcmp(username,emp.user_name)==0&&strcmp(password,emp.password)==0)
            {
                while(choice==1)
                {
                    cout<<"1 PERSONAL DETAILS\n";
                    cout<<"2 SEARCH FOR COUSTMER DETAILS\n";
                    cout<<"3 CHANGE PASSWORD\n";
                    cout<<"ENTER YOUR CHOICE ";
                    cin>>n;
                    system("cls");
                    switch(n)
                    {
                        case 1:  cout<<"NAME - "<<emp.name<<"\n";
                                cout<<"ADRESS - "<<emp.city<<"\t"<<emp.pincode<<"\n";
                                cout<<"AGE - "<<emp.age<<"\n";
                                cout<<"PHONE NUMBER - "<<emp.phone_no<<"\n";
                                break;
                        case 2: cout<<"ENTER THE USERNAME OF THE USER ";
                                cin>>username;
                                system("cls");
                                while(fileuser.read((char*)&user,sizeof(user)))
                                {
                                    if(strcmp(user.user_name,username)==0)
                                    {
                                        while(choice1==1)
                                        {
                                            cout<<"1 PERSONAL DETAILS\n";
                                            cout<<"2 ACCOUNT DETAILS\n";
                                            cout<<"3 USER TRANSACTION HISTORY\n";
                                            cout<<"ENTER YOUR CHOICE : ";
                                            cin>>n1;
                                            system("cls");
                                            switch(n1)
                                            {
                                                case 1: cout<<"NAME - "<<user.name<<"\n";
                                                        cout<<"ADRESS - "<<user.city<<"\t"<<user.pincode<<"\n";
                                                        cout<<"AGE - "<<user.age<<"\n";
                                                        cout<<"PHONE NUMBER - "<<user.phone_no<<"\n";
                                                        break;
                                                case 2: cout<<"AVAILABLE BANK BALANCE = "<<user.account_balance<<"\n";  break;
                                                case 3: user.user_transaction_history(user.user_name);   break;
                                                default: cout<<"\nINVALID INPUT";   break;
                                            }
                                            cout<<"\nTO CONTINUE ENTER 0";
                                            cin>>choice1;
                                            system("cls");
                                        }
                                    }
                                }  break;
                        case 3: cout<<"ENTER THE PREVIOUS PASSWORD ";
                                cin>>password;
                                if(strcmp(password,emp.password)==0)
                                {
                                    cout<<"\nENTER THE NEW  ";
                                    cin>>emp.password;
                                    fileemp.seekp(rec_emp * sizeof(emp));
                                    fileemp.write((char*)&emp,sizeof(emp));
                                }
                                else
                                cout<<"\nPASSWORD ENTERED IS INCORRECT";
                                break;  
                        default: cout<<"\nINVALID CHOICE";  break;
                    }    
                    cout<<"\nENTER 0 TO CONTINUE";
                    cin>>choice;
                    system("cls");   
                }   
            }
        rec_emp++;
        }
    }
    void mgbank_user:: login_account_user()
    {
        mgbank_user sender,receiver;
        transaction trans;
        char password[20],username[20],username_recepient[20],transaction_pin_temp[6];int n,choice=1,amount,rec_sender=0,rec_receiver=0;
        int flag=0,flag1=0;
        string ss;
        cout<<"\nENTER YOUR USERNAME ";
        cin>>username;
        cout<<"\nENTER YOUR PASSWORD ";
        cin>>password;
        system("cls");
        fstream fileuser("USER.DAT",ios::in|ios::out|ios::binary);
        while(fileuser.read((char*)&sender,sizeof(sender)))
        {
            if(strcmp(username,sender.user_name)==0&&strcmp(password,sender.password)==0)
            {
                flag=1;
                while(choice==1)
                {
                    rec_receiver =0;
                    cout<<"1 PERSONAL DETAILS\n";
                    cout<<"2 ACCOUNT DETAILS\n";
                    cout<<"3 MAKE A TRANSACTION\n";
                    cout<<"4 CHANGE PASSWORD\n";
                    cout<<"5 CHANGE TRANSACTION PIN\n";
                    cout<<"6 APPLY FOR A LOAN\n";
                    cout<<"7 TRANSACTION HISTORY\n";
                    cout<<"8 EMI TRACKER\n";
                    cout<<"ENTER YOUR CHOICE ";
                    cin>>n;
                    system("cls");
                    switch(n)
                    {
                        case 1: cout<<"NAME - "<<sender.name<<"\n";
                                cout<<"ADRESS - "<<sender.city<<"\t"<<sender.pincode<<"\n";
                                cout<<"AGE - "<<sender.age<<"\n";
                                cout<<"PHONE NUMBER - "<<sender.phone_no<<"\n";
                                break;
                        case 2: cout<<"AVAILABLE BANK BALANCE = "<<sender.account_balance<<"\n";  break;
                        case 3: 
                            cout<<"ENTER THE RECEPIENTS USERNAME ";
                            cin>>username_recepient;
                            cout<<"ENTER AMOUNT TO BE TRANSFERRED ";
                            cin>>amount;
                        if(amount>sender.account_balance)
                        {
                            cout<<"\nINSUFFICIENT BALANCE";
                            break;
                        }
                        cout<<"ENTER YOUR TRANSACTION PIN ";
                        cin>>transaction_pin_temp;
                        if(strcmp(transaction_pin_temp,sender.transaction_pin)==0)
                        {
                            if(strcmp(sender.user_name,username_recepient)==0)
                            {
                                cout<<"\nCANNOT TRANSFER TO SAME ACCOUNT";
                                break;
                            }
                            fileuser.clear();
                            fileuser.seekg(0,ios::beg);
                            fileuser.seekp(0,ios::beg);
                            while(fileuser.read((char*)&receiver,sizeof(receiver)))
                            {
                                if(strcmp(username_recepient,receiver.user_name)==0)
                                {
                                    flag1=1;
                                    receiver.account_balance = receiver.account_balance + amount;
                                    sender.account_balance = sender.account_balance - amount;
                                    ss = sender.user_name;
                                    ss+=".dat";
                                    ofstream file(ss,ios::binary|ios::app);
                                    strcpy(trans.name,receiver.name);  fflush(stdin);
                                    trans.amt = -1*amount;
                                    trans.final_bank_account = sender.account_balance;
                                    file.write((char*)&trans,sizeof(trans));
                                    file.close();
                                    ss = receiver.user_name;
                                    ss+=".dat";
                                    ofstream filerec(ss,ios::binary|ios::app);
                                    memset(&trans, 0, sizeof(trans));
                                    strcpy(trans.name,sender.name);    fflush(stdin);
                                    trans.amt = amount;
                                    trans.final_bank_account = receiver.account_balance;
                                    filerec.write((char*)&trans,sizeof(trans));
                                    filerec.close();
                                    cout<<"\nTRANSACTION SUCCESSFULL!!!!";
                                    break;
                                }
                                rec_receiver++;
                            }
                            if(flag1==1)
                            {
                                fileuser.seekp(rec_sender * sizeof(sender));
                                fileuser.seekg(rec_sender * sizeof(sender));
                                fileuser.write((char *)&sender, sizeof(sender));
                                fileuser.seekp(rec_receiver * sizeof(receiver));
                                fileuser.write((char *)&receiver, sizeof(receiver));
                            }
                            else
                            {
                            cout<<"\nUSER NOT FOUND";
                            }
                        }
                        else
                        cout<<"\nINVALID TRANSACTION PIN";
                        fileuser.seekp(rec_sender * sizeof(sender));
                        fileuser.seekg(rec_sender * sizeof(sender));
                        break;
                        case 4: 
                            cout<<"ENTER THE PREVIOUS PASSWORD ";
                            cin>>password;
                            if(strcmp(password,sender.password)==0)
                            {
                                cout<<"\nENTER THE NEW  ";
                                cin>>sender.password;
                                fileuser.seekp(rec_sender * sizeof(sender));
                                fileuser.write((char*)&sender,sizeof(sender));
                            }
                            else
                            cout<<"\nPASSWORD ENTERED IS INCORRECT";
                            break;
                        case 5: 
                            cout<<"\nENTER THE PASSWORD OF YOUR ACCOUNT ";
                            cin>>password;
                            if(strcmp(password,sender.password)==0)
                            {
                                cout<<"\nENTER THE NEW TRANSACTION  ";
                                cin>>sender.transaction_pin;
                                fileuser.seekp(rec_sender * sizeof(sender));
                                fileuser.write((char*)&sender,sizeof(sender));
                            }
                            else
                            cout<<"\nPASSWORD ENTERED IS INCORRECT";
                            break;
                        case 6: if(sender.emi_status !=1)
                                    sender.user_loan(rec_sender);
                                else
                                    cout<<"\nYOU CURRENTLY HAVE AN ACTIVE LOAN EMI YOU CANNOT TAKE ANOTHER LOAN\n";
                                break;
                        case 7: sender.user_transaction_history(sender.user_name);   break;
                        case 8: sender.user_emitracker(rec_sender);  break;
                        default: cout<<"INVALID CHOICE";
                    }
                    cout<<"\nENTER 1 TO CONTINUE ";
                    cin>>choice;
                    system("cls");
                }
                break;
            }
            rec_sender++;
        }
        if(flag!=1)
            cout<<"\nINVALID USER ID OR PASSWORD";
        fileuser.close();
    }
    void mgbank_user:: user_loan(int a)
    {
        transaction trans;
        int loan_amount,loan_tenure;
        char password[20],temp[5]="LOAN";
        string ss;
        int current_month, current_year;
        time_t now = time(0);
        tm *ltm = localtime(&now);
        current_month = 1 + ltm->tm_mon;
        current_year  = 1900 + ltm->tm_year;
        fstream fileuser("USER.DAT",ios::in|ios::out|ios::binary); 
        fileuser.seekg(a*sizeof(mgbank_user));
        fileuser.read((char*)this, sizeof(mgbank_user));
        cout<<"ENTER THE REQUIRED LOAN ACCOUNT : ";
        cin>>loan_amount;
        cout<<"ENTER THE TENURE OF THE LOAN (): ";
        cin>>loan_tenure;
        cout<<"ENTER YOUR PASSWORD(AS MENTIONED DURING ACCOUNT CREATION) ";
        cin>>password;
        if(strcmp(this->password,password)==0)
        {
            this->emi_status =1;
            this->emi_start_month = current_month;
            this->emi_start_year = current_year;
            this->account_balance = this->account_balance + loan_amount;
            fileuser.clear();
            fileuser.seekp(a*sizeof(mgbank_user));
            fileuser.write((char*)this,sizeof(mgbank_user));
            ss = this->user_name;
            ss+=".dat";
            ofstream file(ss,ios::binary|ios::app);
            strcpy(trans.name,temp);  fflush(stdin);
            trans.amt = loan_amount;
            trans.final_bank_account = this->account_balance;
            file.write((char*)&trans,sizeof(trans));
            file.close();     
            cout<<"\nYOUR LOAN IS APPROVED AND MONEY IS DEPOSITED IN YOUR ACCOUNT BALANCE";
        }
        else 
        cout<<"\nINVALID PASSWORD";
        fileuser.close();
    }
    void mgbank_user::user_emitracker(int a)
    {
        ifstream fileuser("USER.DAT",ios::in|ios::binary);
        fileuser.seekg(a*sizeof(mgbank_user));
        fileuser.read((char*)this, sizeof(mgbank_user));
        cout<<"LOAN AMOUNT : "<<this->loan_amount<<"\n";
        cout<<"LOAN TENURE : "<<this->loan_tenure*12<<" months\n";
        cout<<"EMI AMOUNT : "<<this->loan_amount<<"\n";
        cout<<"EMI START YEAR AND MONTH : "<<this->emi_start_year<<" "<<this->emi_start_month<<"\n";
    }
    void mgbank_user::user_transaction_history(char* na)
    {
        transaction trans;
        string s = na;
        s+=".dat";
        ifstream filetrans(s,ios::binary);
        cout<<"RECEPIENT/SENDER     AMOUNT     FINAL BANK BALANCE\n";
        while(filetrans.read((char*)&trans,sizeof(trans)))
        {
            cout << trans.name << "\t\t"
                << trans.amt << "\t\t"
               << trans.final_bank_account << "\n";
        }
        filetrans.close();
    }
    int main()
    {
        mgbank_user u1;
        mgbank_employee e1;
        int n,choice=1;
        while(choice!=0)
        {
            cout<<"WELCOME TO MGBANK\n";
            cout<<"1 CREATE ACCOUNT\n2 USER LOGIN\n3 CREATE BANK EMPLOYEE ACCOUNT\n4 EMPLOYEE LOGIN\nENTER YOUR CHOICE :  ";
            cin>>n;
            fflush(stdin);
            system("cls");
            switch(n)
            {
                case 1: u1.create_account_user();  break;
                case 2: u1.login_account_user();  break;
                case 3: e1.create_account_employee();  break;
                case 4: e1.login_account_employee();  break;
                default: cout<<"INVALID INPUT";
            }
            cout<<"\nENTER 0 TO EXIT : ";
            cin>>choice;
            system("cls");
        }
        return 0;
    }
    