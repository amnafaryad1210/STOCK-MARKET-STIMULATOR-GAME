#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include<limits>
#include <windows.h>
#include<fstream>
using namespace std;
void buyOrSell(string &name, string &player, double &money, double &share, double stockPrice, double &finalWealth,ofstream &history)
{
    if (player == "BUY")
    {
        double spend;
        cout<<endl;
        cout << name << " , How much money do you want to spend to buy a share? ";
        cin >> spend;
        while(true)
        {
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid Input!"<<endl;
                cout<<"Please Enter again: ";
                cin >> spend;
            }
            else if (spend > money)
            {
                cout << "You don't have enough money!"<<endl;
                cout<<" Please Enter again: ";
                cin >> spend;

            }
            else if(spend<=0)
            {
                cout<<"Money cannot be negative.It should always be positive!"<<endl;
                cout<<"Please Enter again:";
                cin >> spend;

            }
            else
            {
                break;
            }
        }
        money -= spend;
        share += spend / stockPrice;
        history << name << " bought shares worth Rs: " << spend << " at price Rs: " << stockPrice << ". Shares added: " << (spend / stockPrice) << endl;

    }
    else if (player == "SELL")
    {
        double sell;
        cout<<endl;
        cout << name << " ,How many shares do you want to SELL? : ";
        cin >> sell;
        while(true)
        {
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout <<"Enter value in digits only!"<<endl;
                cout<<"Please Enter again: ";
                cin >> sell;
            }
            else if(sell > share)
            {
                cout << "You don't have enough shares!"<<endl;
                cout<<" Please Enter again: ";
                cin >> sell;


            }
            else if(sell<=0)
            {
                cout<<" Share should always be in positive!"<<endl;
                cout<<" Please Enter again: ";
                cin >> sell;

            }
            else
            {
                break;
            }
        }
        share -= sell;
        money += sell * stockPrice;
        history<< name << " sold " << sell << " shares at price, Rs: " << stockPrice << ". Money added, Rs: " << (sell * stockPrice) << endl;

    }
    finalWealth = money + share * stockPrice;

    cout << " Calculating remaining wealth of  "<< name << "..." <<endl;
    Sleep(2000);
    cout << "Now ," << name << " has Rs: " << money<<endl <<"And " << share << " Shares." << endl;
    cout << "So Total wealth of " << name << " is Rs:" << finalWealth << endl;
    history <<"The current wealth of " << name << " is Rs: " << finalWealth << endl;

}
double profitOrLoss(string name, double initialWealth, double finalWealth, ofstream &history, ofstream &profits)
{
    double result = finalWealth - initialWealth;

    if (result > 0)
    {
        cout << name << " made a PROFIT of Rs: " << result << endl;
        history << name << " made a PROFIT of Rs: " << result << endl;
        profits << name << " made a PROFIT of Rs: " << result << endl;
    }
    else if (result < 0)
    {
        cout << name << " made a LOSS of Rs: " << -result << endl;
        history << name << " made a LOSS of Rs: " << -result << endl;
        profits << name << " made a LOSS of Rs: " << -result << endl;
    }
    else
    {
        cout << name << " made , No PROFIT and No LOSS " << endl;
        history << name << " made , No PROFIT and No LOSS " << endl;
        profits << name << " made , No PROFIT and No LOSS " << endl;


    }

    return result;
}

int main()
{
    int n;
    string name1,name2;
    string player1, player2;
    double currentMoneyPlayer1,currentMoneyPlayer2;
    double currentSharePlayer1,currentSharePlayer2;
    double wealthPlayer1=0.0, wealthPlayer2=0.0,wealthCom=0.0;
    double initialWealthPlayer1 = 0.0, initialWealthPlayer2 = 0.0, initialWealthCom = 0.0;
    double finalWealthPlayer1 = 0.0, finalWealthPlayer2 = 0.0, finalWealthCom = 0.0;


    int choice;
    double stockPrice;

    srand(time(0));
    string compName[10] = {"Hazim", "Faryad", "Mehlab", "Nisar", "Ibrahim","Anwari","Nadia","Chanda","Urooj","Meenal"};
    string comName = compName[rand() % 10];
    double comMoney=(rand() % 901) + 100;
    double comShare=(rand()%41)+10;
    double initialStockPrice = rand() % 100 + 1;


    ofstream history("transaction_history.txt");
    ofstream profits("profits.txt");
    if (!history.is_open() || !profits.is_open())
    {
        cout << "Error in opening file for transaction history or profits." << endl;
        return 1;
    }


    cout<< "    ========================================================" <<endl;
    cout<< "    |  WELCOME TO THE STOCK MARKET SIMULATOR GAME          |" << endl;
    cout<< "    ========================================================" << endl;
    cout<<endl;
    Sleep(1000);
    cout<<"GAME IS MADE BY:- "<<endl;
    cout<<"================================================\n";
    cout<<"|            Amna Faryad FA25-BSE-191          | \n";
    cout<<"|            Azma Fatima FA25-BSE-200          | \n";
    cout<<"================================================ \n";
    Sleep(1000);
    cout<<"SINGLE PLAYER GAME(Enter 1)\n";
    cout<<"MULTIPLAYER GAME(Enter 2)\n";
    cout<<"Enter choice(1/2):";
    cin>>choice;
    while(cin.fail()||(choice!=1&&choice!=2)||choice<=0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Invalid choice!" <<endl;
        cout << "Enter choice 1/2 :";
        cin>>choice;
    }
    if(choice==1)
    {
        cout<<"Enter your name : ";
        cin>>name1;
        cout<< comName << " is Player 2.\n";
        cout<< "\t==================TURN OF " << name1 << " =========\n";

        cout<< name1 <<" , Enter your available balance(in Rupees) :";
        cin>> currentMoneyPlayer1;
        while(true)
        {
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid Input!Enter amount in numbers only ."<<endl;
                cout<<"Please enter again:";
                cin>>currentMoneyPlayer1;
            }
            else if(currentMoneyPlayer1<0)
            {
                cout<<"Invalid Input!Enter positive amount only .";
                cout<<"Please enter again:";

                cin>>currentMoneyPlayer1;
            }
            else
            {
                break;
            }
        }
        cout<<"Now , Enter your Shares:";
        cin>>currentSharePlayer1;
        while(true)
        {
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid Input!Enter amount in numbers only."<<endl;
                cout<<"Please enter again:";
                cin>>currentSharePlayer1;
            }
            else if(currentSharePlayer1<0)
            {
                cout<<"Invalid Input!Enter positive amount only";
                cout<<"Please enter again:";
                cin>>currentSharePlayer1;
            }
            else
            {
                break;
            }
        }
        cout<< "\t===========TURN OF " << comName << " ===========\n";
        cout<< comName << " is entering the amount... " <<endl;
        Sleep(2000);
        cout<< comName << " has balance: "<<comMoney<<endl;

        cout<< comName << " is entering the shares... " <<endl;
        Sleep(2000);
        cout<< comName << " has Shares: "<<comShare<<endl;
        cout<<"Initial Stock Price is :"<<initialStockPrice<<endl;
        cout<<"Calculating Initial Wealth of both Players..."<<endl;
        Sleep(2000);


        initialWealthPlayer1 = currentMoneyPlayer1 + currentSharePlayer1 * initialStockPrice;
        initialWealthCom = comMoney + comShare * initialStockPrice;

        cout << "Initial wealth of " << name1 << " is Rs:" << initialWealthPlayer1 << endl;
        Sleep(1000);
        cout << "Initial wealth of " << comName << " is Rs: " << initialWealthCom << endl;
        history << "Initial wealth of " << name1 << " is Rs: " << initialWealthPlayer1 << endl;
        history << "Initial wealth of " << comName << " is Rs: " << initialWealthCom << endl;
        profits << "Initial wealth of " << name1 << " is Rs: " << initialWealthPlayer1 << endl;
        profits << "Initial wealth of " << comName << " is Rs: " << initialWealthCom << endl;
        cout<<"How many rounds do you want to play?(Write in numbers):";
        cin>>n;
        while(true)
        {
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid input! Enter round(s) in numbers only. "<<endl;
                cout<<"Please enter again :";
                cin>>n;
            }
            else if(n<=0)
            {
                cout<<"Invalid Input!Enter positive amount only: ";
                cout<<"Please enter again :";
                cin>>n;
            }
            else
            {
                break;
            }
        }
        cout<<"Initial Stock Price is :"<<initialStockPrice;

        for(int i=0; i<n; i++)
        {
            stockPrice = rand() % 100 + 1;


            cout <<" Today's current stock is:" << stockPrice << endl ;
            history << "Round " << (i + 1) << " : Stock price changed to Rs: " << stockPrice << endl;

            cout<< "\t==================TURN OF" << name1 << "===================\n";
            cout << name1 <<" , What do you want (BUY/SELL)? ";
            cin >> player1;
            transform(player1.begin(),player1.end(),player1.begin(),::toupper);

            while(player1!="BUY"&&player1!="SELL")
            {
                cout<<"Invalid Input! Enter (BUY/SELL) only."<<endl;
                cout<< "Please Enter Again:";
                cin>>player1;
                transform(player1.begin(),player1.end(),player1.begin(),::toupper);
            }
            buyOrSell(name1, player1, currentMoneyPlayer1, currentSharePlayer1, stockPrice, finalWealthPlayer1,history);

            int comChoice= rand()%2;
            if(comChoice==0&&comMoney>=1)
            {
                double comSpend = (rand() % (int)comMoney) + 1;
                cout<< comName << " is thinking .... " <<endl;
                Sleep(2000);
                cout << comName << " wants to Buy " << comSpend << endl;
                history << comName << " decided to buy worth Rs: " << comSpend << endl;

                comMoney -= comSpend;
                comShare += comSpend / stockPrice;
                history << comName << " bought shares worth Rs:" << comSpend << " at price Rs:" << stockPrice << ". Shares added: " << (comSpend / stockPrice) << endl;


            }
            else if(comChoice==1&& comShare>=1)
            {
                double comSell = (rand() % (int)comShare) + 1;
                cout <<comName<< " wants to Sell "<<comSell<<endl;
                history << comName << " decided to sell " << comSell << " shares" << endl;


                comShare -= comSell;
                comMoney += comSell * stockPrice;
                history << comName << " sold " << comSell << " shares at price in Rs: " << stockPrice << ". Money added i.e. Rs: " << (comSell * stockPrice) << endl;
            }

        }
        finalWealthCom = comMoney + comShare*stockPrice;
        cout << "Calculating Remaining wealth of " << comName << " .... " <<endl;
        Sleep(2000);
        cout <<"Now , " << comName << " has Rs: " << comMoney <<endl<<" and " << comShare << " Shares."<<endl;
        cout << "Total wealth of " << comName << " is: " << finalWealthCom<<endl;
        history << "Current wealth of " << comName << " is Rs: " << finalWealthCom << endl;



        double profit1 = profitOrLoss(name1, initialWealthPlayer1, finalWealthPlayer1, history, profits);
        double profitCom = profitOrLoss(comName, initialWealthCom, finalWealthCom, history, profits);
        history << "Game Result: ";
        profits << "Game Result: ";
        if (profit1 == profitCom)
        {
            cout  << name1 << "IT'S A TIE!" << comName<< endl;
            history << name1 << "IT'S A TIE!" << comName;
            profits << name1 << "IT'S A TIE!" << comName;
        }
        else if (profit1 > profitCom)
        {
            cout << name1 << " WIN THIS GAME!"<< endl;
            history << name1 << " WIN THIS GAME!";
            profits << name1 << " WIN THIS GAME!";
        }
        else
        {
            cout << comName << "WIN THIS GAME!"<< endl;
            history << comName << " WIN THIS GAME!";
            profits << comName << " WIN THIS GAME!";

        }

        history << endl;
        profits << endl;



    }
    else if(choice==2)
    {
        cout<<"Player 1, Enter your name : ";
        cin>>name1;
        cout<<"Player 2, Enter your name : ";
        cin>>name2;

        cout<< "\t===========TURN OF " << name1 << " ===========  \n";

        cout<< name1 <<", Enter your available balance(in Rupees) :";
        cin>> currentMoneyPlayer1;
        while(true)
        {
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid Input!Enter amount in numbers only."<<endl;
                cout<<"Please enter again!:";
                cin>>currentMoneyPlayer1;
            }
            else if(currentMoneyPlayer1<0)
            {
                cout<<"Invalid Input!Enter positive amount only."<<endl;
                cout<<"Please enter again!:";
                cin>>currentMoneyPlayer1;
            }
            else
            {
                break;
            }
        }
        cout<<"Now, Enter your Shares:";
        cin>>currentSharePlayer1;
        while(true)
        {
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid Input!Enter amount in numbers only."<<endl;
                cout<<"Please enter again:";
                cin>>currentSharePlayer1;
            }
            else if(currentSharePlayer1<0)
            {
                cout<<"Invalid Input!Enter positive amount only.";
                cout<<"Please enter again:";
                cin>>currentSharePlayer1;
            }
            else
            {
                break;
            }
        }

        cout<< "     ===========TURN OF " << name2 << " ===========  \n";

        cout<< name2 <<", Enter your available balance(in Rupees) :";
        cin>> currentMoneyPlayer2;
        while(true)
        {

            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid Input!Enter amount in numbers only."<<endl;
                cout<<"Please enter again:";
                cin>>currentMoneyPlayer2;
            }
            else if(currentMoneyPlayer2<0)
            {
                cout<<"Invalid Input!Enter positive amount only."<<endl;
                cout<<"Please enter again!:";
                cin>>currentMoneyPlayer2;
            }
            else
            {
                break;
            }
        }
        cout<<"Now , Enter your Shares:";
        cin>>currentSharePlayer2;
        while(true)
        {
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid Input!Enter amount in numbers only."<<endl;
                cout<<"Please enter again:";
                cin>>currentSharePlayer2;
            }
            else if(currentSharePlayer2<0)
            {
                cout<<"Invalid Input!Enter positive amount only."<<endl;
                cout<<"Please enter again:";
                cin>>currentSharePlayer2;
            }
            else
            {
                break;
            }
        }
        cout<<"Initial Stock Price is :"<<initialStockPrice<<endl;
        cout<<"Calculating Initial Wealth of both Players..."<<endl;
        Sleep(2000);

        initialWealthPlayer1 = currentMoneyPlayer1 + currentSharePlayer1 * initialStockPrice;
        initialWealthPlayer2 = currentMoneyPlayer2 + currentSharePlayer2 * initialStockPrice;
        cout << "Initial wealth of " << name1 << " is Rs:" << initialWealthPlayer1 << endl;
        cout << "Initial wealth of " << name2 << " is Rs:" << initialWealthPlayer2 << endl;
        history << "Initial wealth of " << name1 << " is Rs:" << initialWealthPlayer1 << endl;
        history << "Initial wealth of " << name2 << " is Rs:" << initialWealthPlayer2 << endl;
        profits << "Initial wealth of " << name1 << " is Rs:" << initialWealthPlayer1 << endl;
        profits << "Initial wealth of " << name2 << " is Rs:" << initialWealthPlayer2 << endl;
        cout<<"How many rounds do you want to play?(Write in numbers):";
        cin>>n;
        while(true)
        {
            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout<<"Invalid Input! Enter round(s) in numbers only."<<endl;
                cout<<"Please enter again!:";
                cin>>n;
            }
            else if(n<=0)
            {
                cout<<"Invalid Input!Enter positive amount only."<<endl;
                cout<<"Please enter again:";

                cin>>n;
            }
            else
            {
                break;
            }
        }
        for(int i=0; i<n; i++)
        {
            stockPrice = rand() % 100 + 1;
            cout << "Today's stock randomly changed by: " << stockPrice << endl ;
            cout << name1 <<" , What do you want (BUY/SELL)? ";
            cin >> player1;
            transform(player1.begin(),player1.end(),player1.begin(),::toupper);

            while(player1!="BUY"&&player1!="SELL")
            {
                cout<<"Invalid Input! Enter (BUY/SELL) only."<<endl;
                cout<<"Please enter again:";
                cin>>player1;
                transform(player1.begin(),player1.end(),player1.begin(),::toupper);
            }
            buyOrSell(name1, player1, currentMoneyPlayer1, currentSharePlayer1, stockPrice, finalWealthPlayer1,history);
            cout << name2 <<" , What do you want (BUY/SELL)? ";
            cin >> player2;
            transform(player2.begin(),player2.end(),player2.begin(),::toupper);

            while(player2!="BUY"&&player2!="SELL")
            {
                cout<<"Invalid Input! Enter (BUY/SELL) only."<<endl;
                cout<< " Please Enter Again:";
                cin>>player2;
                transform(player2.begin(),player2.end(),player2.begin(),::toupper);
            }
            buyOrSell(name2, player2, currentMoneyPlayer2, currentSharePlayer2, stockPrice, finalWealthPlayer2,history);
        }
        double profit1 = profitOrLoss(name1, initialWealthPlayer1, finalWealthPlayer1, history, profits);
        double profit2 = profitOrLoss(name2, initialWealthPlayer2, finalWealthPlayer2, history, profits);


        history << "Game Result: ";
        profits << "Game Result: ";
        if (profit1 == profit2)
        {
            cout << name1 << " IT'S A TIE! " << name2 << endl;
            history << name1 << " IT'S A TIE! " << name2;
            profits << name1 << " IT'S A TIE! " << name2;
        }
        else if (profit1 > profit2)
        {
            cout << name1 << " WIN THIS GAME! " << endl;
            history << name1 << " WIN THIS GAME!";
            profits << name1 << " WIN THIS GAME!";
        }
        else
        {
            cout << name2 << " WIN THIS GAME! " << endl;
            history << name2 << " WIN THIS GAME!";
            profits << name2 << " WIN THIS GAME!";
        }
        history << endl;
        profits << endl;


    }

    cout<<endl;
    cout<<  " CONGRATULATIONS\n";
    cout << "\t======================THE END==========================" << endl;

    history.close();
    profits.close();


    return 0;
}
