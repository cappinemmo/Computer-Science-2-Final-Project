#include "Card.h"
#include "Poker.h"
#include <iostream>
#include <string>
#include "Blackjack.h"
using namespace std;

int main(){
	char selection;
	cout<<"Welcome to the Casino!"<<endl;
	cout<<"Would you like to play Poker (P), Blackjack (B), or Show the Deck (D)?"<<endl;
	cin>>selection;
	if (selection=='P' || selection=='p')
	{
		Poker deck;
		deck.Getbet();
	}
	
	else if (selection=='B' ||selection=='b')
	{
		Blackjack deck;
		deck.Getbet();
	}
	else if (selection=='D' ||selection=='d')
	{
		Card deck;
		deck.ShuffleCard();
		for (int i=1;i<=4;i++)
		{
			deck.PrintCard(13);
		}
	}
	else
		cout<<"Improper selection";
	
	return 0;

};		
