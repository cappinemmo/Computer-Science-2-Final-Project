#include <iostream>
#include "Blackjack.h"
#include "Card.h"
using namespace std;

const int playerS=0;
const int dealerS=26;

Blackjack::Blackjack()
{
	cout<<"Welcome to Blackjack!"<<endl;
	cout<<"Enter Amount of Money to Play"<<endl;
	cin>>startCash;
	cash=startCash;
	insurance=false;
}
void Blackjack::Getbet()
{
	insurance=false;
	char selection;
	cout<<"Do You Want to Play(Y/N)?"<<endl;
	cout<<"Do You Want to Check Your Balance(B)?"<<endl;
	cin>>selection;
	if (selection=='y' || selection=='Y')
        {
                cout<<"How Much Would You Like to Bet?"<<endl;
                cin>>bet;
                if (bet>cash || bet<=0)
                {
                        cout<<"Bet must be grater than 0 and less then your current cash; ($"<<getCash()<<")"<<endl;
                        cout<<"Try Again!"<<endl;       
                        cin>>bet;
                }
                if (bet>cash || bet<=0)
                {
                        cout<<"Invalid Number"<<endl;
                        Getbet();
                }
        cash-=bet;
        Deal();
        }
	else if (selection=='n' || selection=='N')
        {
                cout<<"Thanks for Playing"<<endl;
                cout<<"You Ended the Game With..."<<endl;
                cout<<"$"<<cash<<endl;
                cout<<"You Made a Total of..."<<endl;
                cout<<"$"<<Startcash()-getCash()<<endl;
                cout<<"Thank you for playing!"<<endl;
        }
	else if (selection=='B' || selection=='b')
        {
                cout<<"Current Balance..."<<endl;
                cout<<"$"<<cash<<endl;
                Getbet();
        }
	else
	{
		cout<<"Uh Oh, Try Again"<<endl;
		Getbet();
	}

};
int Blackjack::getCash()
{
	return cash;
}
int Blackjack::Startcash()
{
	return startCash;
}
void Blackjack::Deal()
{
	ShuffleCard();
	cout<<"Here are Your Starting Cards"<<endl;
	Card::setNext(playerS); playerTotal=2; PrintCard(playerTotal); //full start print(player)
	cout<<"Here is the Dealers first Card (The other is hidden)"<<endl;

	Card::setNext(dealerS); dealerTotal=2; PrintCard(dealerTotal-1); //full start print(dealer)
	if (Card::num(26)==1)
	{
		char selection;
		cout<<"The Dealer has an Ace, Do You want Insurance?(Y/N) (50% refund)"<<endl;
		cin>>selection;
		if (selection=='y' || selection=='Y')
		{
			cout<<"You are no Insured for a Dealer Blackjack!"<<endl;
			insurance=true;
			cash-=bet/2;
		}
		else if (selection=='N' || selection=='n')
			cout<<"No Insurance, Good Luck!"<<endl;
		else
			cout<<"Error, Default to no insurance, good luck!"<<endl;
	}
	playerTurn();
}
void Blackjack::playerTurn()
{
	Card::setNext(playerS);
	if (bustCheck(playerS,playerTotal))
	{
		cout<<"BUST! You Went Over 21!"<<endl;
		Rewards();
	}
	else if (BJCheck(playerS))
	{
		cout<<"You Got a BlackJack! Now it is the Dealers turn"<<endl;
		Card::setNext(dealerS);
        	PrintCard(dealerTotal);

		dealerTurn();
	}
	else
	{
		int play;
		cout<<"Enter 1 to Get Another Card, Enter 0 To Hold"<<endl;
		cin>>play;
		if (play==1)
		{
			playerTotal++;
			cout<<"Here are Your Cards After a Hit!"<<endl;
			PrintCard(playerTotal);
			Card::setNext(playerS);
			playerTurn();
		}
		else if (play==0)
		{
			cout<<"You Have Choosen to Hold"<<endl;
			cout<<"The Dealer Will Now Draw"<<endl;
			Card::setNext(dealerS);
        		PrintCard(dealerTotal);

			dealerTurn();
		};
	};
};
void Blackjack::dealerTurn()
{
	Card::setNext(dealerS);
	if (bustCheck(dealerS,dealerTotal))
        {
                cout<<"BUST! The Dealer Went Over 21!"<<endl;
                Rewards();
        }
        else if (BJCheck(dealerS))
        {
                Rewards();
        }
        else
	{
		int Ace=0;
        	int total=0;
        	for (int i=dealerS;i<dealerS+dealerTotal;i++)
        	{
                	if (Card::num(i)==1)
                        Ace++;
        	}
        	for (int i=dealerS;i<dealerS+dealerTotal;i++)
        	{
                	if (Card::num(i)>9)
                        	total+=10;
                	else if (Card::num(i)==1)
                        	total+=11;
                	else
                        	total+=Card::num(i);
        	}
		if (total>17 && total<=21)
		{
                        cout<<"The Dealer is done Drawing"<<endl;
                        Rewards();
                }
		else if (total<17)
		{       
                        dealerTotal++;
                        PrintCard(dealerTotal);
                        Card::setNext(dealerS);
                        dealerTurn();
                }
        	else if (total<27 && Ace>=1)
		{       
                        dealerTotal++;
                        PrintCard(dealerTotal);
                        Card::setNext(dealerS);
                        dealerTurn();
                }
        	else if (total<37 && Ace>=2)
		{       
                        dealerTotal++;
                        PrintCard(dealerTotal);
                        Card::setNext(dealerS);
                        dealerTurn();
                }
        	else if (total<47 && Ace>=4)
		{       
                        dealerTotal++;
                        PrintCard(dealerTotal);
                        Card::setNext(dealerS);
                        dealerTurn();
                }
		else
		{
			cout<<"The Dealer is done Drawing"<<endl;
			Rewards();
		};
	};
};
	
bool Blackjack::bustCheck(int index, int count)
{	
	int Ace=0;
	int total=0;
	for (int i=index;i<count;i++)
	{
		if (Card::num(i)==1)
			Ace++;
	}
	for (int i=index;i<count;i++)
	{

		if (Card::num(i)>9)
			total+=10;
		else if (Card::num(i)==1)
			total+=11;
		else 
			total+=Card::num(i);
	}	
	if (total>21 && Ace<1)
		return true;
	else if (total>31 && Ace<2)
		return true;
	else if (total>41 && Ace<3)
		return true;
	else if (total>51 && Ace<4)
		return true;
	else if (total>61 && Ace<5)
		return true;
	else
		return false;
};
bool Blackjack::BJCheck(int index)
{
	if (Card::num(index)==1 && Card::num(index+1)>9)
		return true;
	else if (Card::num(index+1)==1 && Card::num(index)>9)
		return true;
	else
		return false;
};
void Blackjack::Rewards()
{
	int finalplayer;
	int finaldealer;
	int Ace=0;
        int total=0;
        for (int i=playerS;i<playerTotal;i++)
        {
                if (Card::num(i)==1)
                Ace++;
        }
        for (int i=playerS;i<playerTotal;i++)
        {
                if (Card::num(i)>9)
                        total+=10;
                else if (Card::num(i)==1)
                        total+=11;
                else
                        total+=Card::num(i);
        }
	while (total>21 && Ace>0)
	{
		Ace-=1;
		total-=10;
	}
	finalplayer=total;
	Ace=0;
        total=0;                             
        for (int i=dealerS;i<dealerS+dealerTotal;i++)           
        {
                if (Card::num(i)==1)
                Ace++;
        }
        for (int i=dealerS;i<dealerS+dealerTotal;i++)
        {
                if (Card::num(i)>9)
                        total+=10;
                else if (Card::num(i)==1)
                        total+=11;
                else
                        total+=Card::num(i);
        }                
        while (total>21 && Ace>0)
        {       
                Ace-=1;
                total-=10;
        }       
        finaldealer=total;
	if (BJCheck(playerS) && finaldealer!=21)
        {
                cout<<"You Got a BlackJack!"<<endl;
                cout<<"You won $"<<bet*3;
                cash+=bet*3;
                cout<<endl<<"Your Initial Balance was: $"<<Startcash()<<endl;
                cout<<"Your Current Balance is: $"<<getCash()<<endl;
                Getbet();
        }
        else if (BJCheck(dealerS) && finalplayer!=21)
        {
                cout<<"The Dealer got a BlackJack!"<<endl;
                if (insurance)
                {
                        cout<<"Lucky You had Insurance!"<<endl;
                        cout<<"You won $"<<bet*1;
                        cash+=bet*1;
                }
                else
                {
                        cout<<"You Did Not Have Insurance!"<<endl;
                        cout<<"You won $"<<bet*0;
                        cash+=bet*0;
                }
                cout<<endl<<"Your Initial Balance was: $"<<Startcash()<<endl;
                cout<<"Your Current Balance is: $"<<getCash()<<endl;
                Getbet();
        }
	else if (finalplayer>21 && finaldealer<=21)
	{
                cout<<"You Lost to the Dealer!"<<endl;
                cout<<"You won $"<<bet*0;
                cash+=bet*0;
                cout<<endl<<"Your Initial Balance was: $"<<Startcash()<<endl;
                cout<<"Your Current Balance is: $"<<getCash()<<endl;
                Getbet();
        }  
	else if (finaldealer>21 && finalplayer<=21)
	{
                cout<<"You Beat the Dealer!"<<endl;
                cout<<"You won $"<<bet*2;
                cash+=bet*2;
                cout<<endl<<"Your Initial Balance was: $"<<Startcash()<<endl;
                cout<<"Your Current Balance is: $"<<getCash()<<endl;
                Getbet();
        }
	else if (finalplayer>finaldealer && finalplayer<=21)
	{
		cout<<"You Beat the Dealer!"<<endl;
		cout<<"You won $"<<bet*2;
		cash+=bet*2;
		cout<<endl<<"Your Initial Balance was: $"<<Startcash()<<endl;
		cout<<"Your Current Balance is: $"<<getCash()<<endl;
		Getbet();
	}
	else if (finalplayer==finaldealer && finalplayer<=21)
	{
		cout<<"You Tied the Dealer!"<<endl;
                cout<<"You won $"<<bet*1;
                cash+=bet*1;
                cout<<endl<<"Your Initial Balance was: $"<<Startcash()<<endl;
                cout<<"Your Current Balance is: $"<<getCash()<<endl;
                Getbet();
	}
	else if (finalplayer<finaldealer && finaldealer<=21)
	{
                cout<<"You Lost to the Dealer!"<<endl;
                cout<<"You won $"<<bet*0;
                cash+=bet*0;
                cout<<endl<<"Your Initial Balance was: $"<<Startcash()<<endl;
                cout<<"Your Current Balance is: $"<<getCash()<<endl;
                Getbet();
        }
	else
	{
		cout<<"not Sure"<<endl;
		Getbet();
	}
};
