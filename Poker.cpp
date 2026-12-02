#include <iostream>
#include "Poker.h"
#include "Card.h"
using namespace std;

Poker::Poker()
{
	cout<<"Welcome to Poker!"<<endl;
	cout<<"Enter Amount of Money to Play"<<endl;
	cin>>startCash;
	cash=startCash;
}
void Poker::Getbet()
{
	ShuffleCard();
	char selection;
	cout<<"Do You Want to Play(Y/N)"<<endl;
	cout<<"Do you Want to Check Your Balance(B)"<<endl;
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
	if (selection=='n' || selection=='N')
	{
		cout<<"Thanks for Playing"<<endl;
		cout<<"You Ended the Game With..."<<endl;
		cout<<"$"<<cash<<endl;
		cout<<"You Made a Total of..."<<endl;
		cout<<"$"<<Startcash()-getCash()<<endl;
		cout<<"Thank you for playing!"<<endl;
	}
	if (selection=='B' || selection=='b')
	{
		cout<<"Current Balance..."<<endl;
		cout<<"$"<<cash<<endl;
		Getbet();
	}
};
void Poker::Deal()
{
	PrintCard(5);
	int selection;
	for (int i=0;i<=4;i++)
	{
		if (num(i)==11)
			cout<<"J";
		else if (num(i)==12)
			cout<<"Q";
		else if (num(i)==13)
			cout<<"K";
		else if (num(i)==1)
			cout<<"A";
		else
			cout<<num(i);
		cout<<pic(i)<<": Hold(1) or Redraw(0)?";
		cin>>selection;
		if (selection==0)
		{
			Card::setnum(i,num(i+5));
			Card::setpic(i,pic(i+5));
		}
	}
	Card::setNext(0);
	PrintCard(5);
	Rewards();
}
void Poker::Rewards()
{
	Sort();
	if (RoyalStraightFlush())
	{
		cash+=bet*100000;
		cout<<"You Got a Royal Straight Flush!(x100,000)"<<endl;
		cout<<"You won $"<<bet*100000;
	}
	else if (StraightFlush())
        {
                cash+=bet*10000; 
                cout<<"You Got a Straight Flush!(x10,000)"<<endl;
                cout<<"You won $"<<bet*10000;
        }
	else if (FourCard())     
        {
                cash+=bet*1000; 
                cout<<"You Got a Four Pair!(x1,000)"<<endl; 
                cout<<"You won $"<<bet*1000; 
        }
	else if (FullHouse())     
        {
                cash+=bet*100; 
                cout<<"You Got a Full House!(x100)"<<endl; 
                cout<<"You won $"<<bet*100; 
        }
	else if (Flush())   
        {
                cash+=bet*10;   
                cout<<"You Got a Flush!(x10)"<<endl;    
                cout<<"You won $"<<bet*10;    
        }
	else if (Straight())    
        {
                cash+=bet*6;   
                cout<<"You Got a Straight!(x6)"<<endl;    
                cout<<"You won $"<<bet*6;    
        }
	else if (Triple()) 
        {
                cash+=bet*4;     
                cout<<"You Got a Three of a Kind!(x4)"<<endl;            
                cout<<"You won $"<<bet*4;      
        }
	else if (TwoPair()) 
        {
                cash+=bet*2;     
                cout<<"You Got a Pair!(x2)"<<endl;            
                cout<<"You won $"<<bet*2;      
        }
	else if (HighCard()) 
        {
                cash+=bet*1;     
                cout<<"You Got a Face Card!(x1)"<<endl;            
                cout<<"You won $"<<bet*1;      
        }
	else 
        {     
                cout<<"You Didn't Win!"<<endl;            
                cout<<"You won $"<<bet*0;      
        };
	cout<<endl<<"Your Initial Balance was: $"<<Startcash()<<endl;
	cout<<"Your Current Balance is: $"<<getCash()<<endl;
	Getbet();
};
void Poker::Sort()
{
    	for (int i = 0; i < 4; ++i)
	{
        	int minIndex = i;
        	for (int j = i + 1; j < 5; ++j)
		{
            		if (num(j) < num(minIndex))
                	minIndex = j;
            	};
        	if (minIndex != i)
		{
        		int temp = num(i);
			Card::setnum(i,num(minIndex));
			Card::setnum(minIndex,temp);
        	};
    	};
};
int Poker::getCash()
{
	return cash;
}
bool Poker::HighCard()
{
	return (num(0)==1 || num(4)>10);
};
bool Poker::TwoPair()
{
	for (int i=0;i<4;i++)
	{
		if (num(i)==num(i+1))
			return true;
	};
	return false;
};
bool Poker::Triple()
{
	for (int i=0;i<3;i++)
	{
		if ((num(i)==num(i+1)) && (num(i+1)==num(i+2)))
			return true;
	};
	return false;
};
bool Poker::Straight()
{
	bool top4=true;
	for (int i=1;i<=4;i++)
	{
		if (num(i)!=i+10)
			top4=false;
	}
	if (top4)
	{
		if (num(0)==1)
			return true;
	}
	for (int i=0;i<4;i++)
	{
		if (num(i) + 1 != num(i+1))
			return false;
	};
	return true;
};
bool Poker::Flush()
{
	for (int i=0;i<4;i++)
	{
		if (pic(i) != pic(i+1))
				return false;
	};
	return true;
};
bool Poker::FullHouse()
{
	if (num(0)==num(1) && num(1)==num(2))
	{
		if (num(3)==num(4))
			return true;
	}
	else if (num(0)==num(1))
	{
		if (num(2)==num(3) && num(3)==num(4))
			return true;
	};
	return false;
};
bool Poker::FourCard()
{
	if (num(1)==num(2) && num(2)==num(3))
	{
		if (num(0)==num(1) || num(4)==num(1))
			return true;
	};
	return false;
};
bool Poker::StraightFlush()
{
	return (Straight() && Flush());
};
bool Poker::RoyalStraightFlush()
{
	return (StraightFlush() && num(4)==13 && num(0)==1);
};
int Poker::Startcash()
{
	return startCash;
};
	










