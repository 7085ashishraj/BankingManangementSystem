#include<bits/stdc++.h>
using namespace std;

class BankAccount{
    private:
    string name;
    int accountNo = 0;
    int balance = 0;
    string branchName;

    //using static data member
    static int nextAccountNo;
    static int totalAccounts;
    static int activeAccounts;

    
    public:
    void displayDetails() const{
        cout<<"Name: "<<name<<endl;
        cout<<"Account Number: "<<accountNo<<endl;
        cout<<"Balance: "<<balance<<endl;
        cout<<"Branch Name: "<<branchName<<endl;
    }

    void showBalance() const{
        cout<<"Balance: "<<balance<<endl;
    }


    //isse use karne me loophole hai, bcaz balance after withdrawl fir se initial jitna hi restore ho jaayga!!
    //so better-use constructor

    // void setDetails(string name, int accountNo, int balance, string branchName){
    //     if(balance < 0){
    //         cout<<"Invalid amount"<<endl;
    //         return;
    //     } 
    //     this->name = name;
    //     this->accountNo = accountNo;
    //     this->balance = balance;
    //     this->branchName = branchName;
    // }

    // BankAccount(string name, int accountNo, int balance, string branchName){
    //     if(balance < 0){
    //         throw invalid_argument("Invalid Initial Balance");
    //     }

    //     this->name = name;
    //     this->accountNo = accountNo;
    //     this->balance = balance;
    //     this->branchName = branchName;

    //     cout<< "Account Created Successfully"<<endl;
    // }

    //constructor with member initializer list
    BankAccount(string n, int b, string brName):
    name(n),balance(b), branchName(brName){
        if(b < 0) throw invalid_argument("Invalid Initial Balance");
        
        accountNo = nextAccountNo++;
        totalAccounts++;
        activeAccounts++;

        cout<< "Account Created Successfully" << endl;
    }; 

    ~BankAccount(){
        activeAccounts--;
        cout << "Account object destroyed: "<<name <<endl;
    }



    BankAccount& deposit(int amount){
        if(amount <= 0){
            cout<<"Invalid deposit amount"<<endl;
            return *this;
        }

        //Integer overflow avoid karna padega
        if(amount > INT_MAX - balance){
            cout<<"Balance limit exceeded"<<endl;
            return *this;
        }

        balance += amount;
        cout<<"Final balance: "<<balance<<endl;
        cout<<"Deposit Successful"<<endl;

        return *this;
    }

    BankAccount& withdraw(int amount){
        if(amount <= 0){
            cout<<"Invalid amount"<<endl;
            return *this;
        }
        if(balance < amount){
            cout<<"Insuffiecient Balance"<<endl;
            return *this;
        }
        balance -= amount;

        cout<<"Transaction Successfull ho gyaaa!!!"<<endl;
        return *this;
    }

    void showAddress(){
        cout<< "Object address: "<<this << endl;
    }

    int getBalance() const{ //don't modify my balance so we use const just to make read-only function
        return balance;
    }

    static int getTotalAccounts(){
        return totalAccounts;
    }

    static int getActiveAccounts(){
        return activeAccounts;
    }

    int getAccountNo() const{
        return accountNo;
    }
};

int BankAccount::nextAccountNo = 5777;
int BankAccount::totalAccounts = 0;
int BankAccount::activeAccounts = 0;

int main(){
    BankAccount acc1("Ashish",  50000, "Ludhiana");
    BankAccount acc2("Ayush",  40000, "Delhi");
    BankAccount acc3("Aditya",  50000, "Chandigarh");

    
    acc1.showAddress();
    cout<< "Address from main: "<< &acc1<<endl;

    

    acc1.deposit(10000)
    .withdraw(5000)
    .deposit(2000)
    .withdraw(7000)
    .showBalance();

    cout<<acc1.getAccountNo()<<endl;
    cout<<acc2.getAccountNo()<<endl;
    cout<<acc3.getAccountNo()<<endl;

    cout<<BankAccount::getTotalAccounts()<<endl;
    cout<<BankAccount::getActiveAccounts()<<endl;
    

    //to verify if one transaction is not affecting other one
    cout << acc1.getBalance() << endl;
    cout << acc2.getBalance() << endl;
    cout << acc3.getBalance() << endl;

    return 0;
}
