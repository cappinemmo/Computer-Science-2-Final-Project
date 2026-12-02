#ifndef POKER_H
#define POKER_H

#include "Card.h"
#include <iostream>
using namespace std;

class Poker : public Card {
public:
	Poker();
	void Deal();
	int Startcash();
	void Getbet();
	void Swapcards();
	int getCash();
private:
	int startCash;
	int cash;
	int bet;
	void Rewards();
	int currentcard;
	bool HighCard();
	bool TwoPair();
	bool Triple();
	bool Straight();
	bool Flush();
	bool FullHouse();
	bool FourCard();
	bool StraightFlush();
	bool RoyalStraightFlush();
	void Sort();
};
#endif
