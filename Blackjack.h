#ifndef BLACKJACK_H
#define BLACKJACK_H

#include <iostream>
#include "Card.h"

using namespace std;

class Blackjack : public Card {
public:
	Blackjack();
	void Getbet();
	int getCash();
	int Startcash();
	void Deal();
private:
	void Rewards();
	void playerTurn();
	void dealerTurn();
	bool BJCheck(int);
	bool bustCheck(int, int);
	bool insurance;
	int playerTotal;
	int dealerTotal;
	int startCash;
	int cash;
	int bet;
};
#endif
