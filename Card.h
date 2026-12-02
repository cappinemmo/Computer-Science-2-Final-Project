#ifndef CARD_H
#define CARD_H

#include <string>
#include <iostream>

using namespace std;

struct ACard{
	int num;
	string pic;
};

class Card {
private:
	ACard deck[52];
	int next;
public:
	Card();
	void PrintCard(int);
	void ShuffleCard();
	string pic(int);
	int num(int);
	void setnum(int,int);
	void setpic(int,string);
	void setNext(int);
};
#endif
