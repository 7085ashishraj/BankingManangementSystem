#include<bits/stdc++.h>
using namespace std;

class BankAccount{
    private:
    string name;
    int accountNo = 0;
    int balance = 0;
    string branchName;
    
    public:
    void displayDetails(){
        cout<<"Name: "<<name<<endl;
        cout<<"Account Number: "<<accountNo<<endl;
        cout<<"Balance: "<<balance<<endl;
        cout<<"Branch Name: "<<branchName<<endl;
    }

    void showBalance(){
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

    BankAccount(string name, int accountNo, int balance, string branchName){
        if(balance < 0){
            throw invalid_argument("Invalid Initial Balance");
        }

        this->name = name;
        this->accountNo = accountNo;
        this->balance = balance;
        this->branchName = branchName;

        cout<< "Account Created Successfully"<<endl;
    }

    //constructor with member initializer list
    // BankAccount(string n, int a, int b, string brName):
    // name(n),accountNo(a),balance(b), branchName(brName){}; 

    ~BankAccount(){
        cout << "Account object destroyed: "<<name <<endl;
    }



    void deposit(int amount){
        if(amount <= 0){
            cout<<"Invalid deposit amount"<<endl;
            return;
        }

        //Integer overflow avoid karna padega
        if(amount > INT_MAX - balance){
            cout<<"Balance limit exceeded"<<endl;
            return;
        }

        balance += amount;
        cout<<"Final balance: "<<balance<<endl;
        cout<<"Deposit Successful"<<endl;
    }

    void withdraw(int amount){
        if(amount <= 0){
            cout<<"Invalid amount"<<endl;
            return;
        }
        if(balance < amount){
            cout<<"Insuffiecient Balance"<<endl;
            return;
        }
        balance -= amount;

        cout<<"Transaction Successfull ho gyaaa!!!"<<endl;
    }

    int getBalance(){
        return balance;
    }
};

int main(){
    BankAccount acc1("Ashish", 5777, 50000, "Ludhiana");
    BankAccount acc2("Ayush", 5778, 40000, "Delhi");
    BankAccount acc3("Aditya", 5779, 50000, "Chandigarh");

    // acc1.setDetails("Ashish", 5777, 50000, "Ludhiana");
    // acc2.setDetails("Ayush", 5778, 40000, "Delhi");
    // acc3.setDetails("Aditya", 5779, 50000, "Chandigarh");

    // acc1.name = "Ashish";
    // acc1.accountNo = 5777;
    // acc1.balance = 50000;
    // acc1.branchName = "Ludhiana";

    // acc2.name = "Ayush";
    // acc2.accountNo = 5778;
    // acc2.balance = 40000;
    // acc1.branchName = "Delhi";

    // acc3.name = "Aditya";
    // acc3.accountNo = 5779;
    // acc3.balance = 60000;
    // acc1.branchName = "Chandigarh";

    // acc1.balance = 70000;

    acc1.displayDetails();
    acc2.displayDetails();
    acc3.displayDetails();

    acc1.showBalance();
    acc2.showBalance();
    acc3.showBalance();

    acc1.deposit(10000);
    acc1.withdraw(5000);
    // acc1.deposit(-2000);
    // acc1.withdraw(100000);
    // acc1.withdraw(-500);
    // acc1.deposit(0);
    // acc1.withdraw(0);
    // acc1.withdraw(55000);
    // acc1.withdraw(1);

    //to verify if one transaction is not affecting other one
    cout << acc1.getBalance() << endl;
    cout << acc2.getBalance() << endl;
    cout << acc3.getBalance() << endl;

    return 0;
}
