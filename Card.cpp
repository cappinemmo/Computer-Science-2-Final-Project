#include "Card.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

Card::Card()
{
	cout<<"making deck"<<endl;
	for (int k=1;k<=4;k++)
	{
		for (int i=1;i<=13;i++)
		{
			deck[((k-1)*13)+i-1].num=i;
			if (k==1)
			deck[((k-1)*13)+i-1].pic="\xe2\x99\xa0";
			if (k==2)
			deck[((k-1)*13)+i-1].pic="\xe2\x99\xa3";
			if (k==3)
			deck[((k-1)*13)+i-1].pic="\xe2\x99\xa5";
			if (k==4)
			deck[((k-1)*13)+i-1].pic="\xe2\x99\xa6";
		}
	}
	ShuffleCard();
	next=0;
	//for (in
	//	cout<<"Card: "<<deck[i].num<<" "<<deck[i].pic<<" Created"<<endl;
}

void Card::ShuffleCard()
{
	cout<<"starting to shuffle"<<endl;
	int rnum1;
	int rnum2;
	srand(time(0));
	srand((unsigned)time(NULL));
	ACard temp;
	for (int i=0;i<=200;i++)
	{
		rnum1=rand()%52;
		rnum2=rand()%52;
		//cout<<rnum1<<" "<<rnum2<<endl;
		temp.num=deck[rnum1].num;
		temp.pic=deck[rnum1].pic;
		//cout<<temp.num<<"--"<<temp.pic<<endl;
		deck[rnum1].num=deck[rnum2].num;
		deck[rnum1].pic=deck[rnum2].pic;
		deck[rnum2].num = temp.num;
		deck[rnum2].pic = temp.pic;
	}
	next=0;
	//for (int i=0;i<=51;i++)
	//cout<<deck[i].num<<" "<<deck[i].pic<<endl;
}
void Card::PrintCard(int num){
	//TOP LINE
	for (int i=1;i<=num;i++)
		cout<<"--------- ";

	cout<<endl;
	
	//Line 1
	for (int i=1;i<=num;i++)
	{
		if (deck[next].num==1)
			cout<<"|A      | ";
		else if (deck[next].num==11)
			cout<<"|"<<deck[next].pic<<"J     | ";
		else if (deck[next].num==12)
                        cout<<"|"<<deck[next].pic<<"Q     | ";
		else if (deck[next].num==13)
                        cout<<"|"<<deck[next].pic<<"K     | ";
		else if (deck[next].num==10)
                        cout<<"|10     | ";
		else
			cout<<"|"<<deck[next].num<<"      | ";
	next+=1;
	}

	cout<<endl;
	next-=num;

	//Line 2
	for (int i=1;i<=num;i++)
	{
		if (deck[next].num==3)
			cout<<"|   "<<deck[next].pic<<"   | ";
		else if (deck[next].num < 3 || deck[next].num > 10)
			cout<<"|       | ";
		else
			cout<<"| "<<deck[next].pic<<"   "<<deck[next].pic<<" | ";
	next+=1;
	}

	cout<<endl;
	next-=num;
	
	//Line 3
	for (int i=1;i<=num;i++)
        {
                if (deck[next].num==2 || (deck[next].num>6 && deck[next].num <11))
                        cout<<"|   "<<deck[next].pic<<"   | ";
                else    
                        cout<<"|       | ";
        next+=1;
	}               
        
        cout<<endl;
        next-=num;
	

	//Line 4
	for (int i=1;i<=num;i++)
        {
                if (deck[next].num==9 || deck[next].num==10)
                        cout<<"| "<<deck[next].pic<<"   "<<deck[next].pic<<" | ";    
                else    
                        cout<<"|       | ";                                   
        next+=1;
	}               
        
        cout<<endl;
        next-=num;

	//Line 5
	for (int i=1;i<=num;i++)
        {
                if (deck[next].num==1 || (deck[next].num==3 || deck[next].num==5))
                        cout<<"|   "<<deck[next].pic<<"   | ";    
                else if (deck[next].num>5 && deck[next].num<9)
			cout<<"| "<<deck[next].pic<<"   "<<deck[next].pic<<" | ";
		else
                        cout<<"|       | ";                                   
        next+=1;
	}               
        
        cout<<endl;
        next-=num;

	//Line 6
	for (int i=1;i<=num;i++)
        {
                if (deck[next].num==9 || deck[next].num==10)
                        cout<<"| "<<deck[next].pic<<"   "<<deck[next].pic<<" | ";    
                else    
                        cout<<"|       | ";                                   
        next+=1;
	}               
        
        cout<<endl;
        next-=num;

	//Line 7
	for (int i=1;i<=num;i++)
        {
                if (deck[next].num==2 || deck[next].num==8 || deck[next].num ==10)
                        cout<<"|   "<<deck[next].pic<<"   | ";    
                else    
                        cout<<"|       | ";                                   
        next+=1;
	}               
        
        cout<<endl;
        next-=num;

	//Line 8
	for (int i=1;i<=num;i++)
        {
                if (deck[next].num==3)
                        cout<<"|   "<<deck[next].pic<<"   | ";    
                else if (deck[next].num>3 && deck[next].num<11)    
                        cout<<"| "<<deck[next].pic<<"   "<<deck[next].pic<<" | ";
		else
			cout<<"|       | ";
        next+=1;
	}               
        
        cout<<endl;
        next-=num;

	//Line 9
	for (int i=1;i<=num;i++)
        {
        	if (deck[next].num==1)
                        cout<<"|      A| ";
                else if (deck[next].num==11)
                        cout<<"|     J"<<deck[next].pic<<"| ";
                else if (deck[next].num==12)
                        cout<<"|     Q"<<deck[next].pic<<"| ";
                else if (deck[next].num==13)
                        cout<<"|     K"<<deck[next].pic<<"| ";
                else if (deck[next].num==10)
                        cout<<"|     10| ";
                else
                        cout<<"|      "<<deck[next].num<<"| ";                                   
        next+=1;
	}

	cout<<endl;
	//Bottom Line
        
	for (int i=1;i<=num;i++)
                cout<<"--------- ";
        
	cout<<endl;
};
string Card::pic(int x)
{
	return (deck[x].pic);
};
int Card::num(int x)
{
	return (deck[x].num);
};
void Card::setnum(int x,int y)
{
	deck[x].num=y;
};
void Card::setpic(int x, string y)
{
	deck[x].pic=y;
};
void Card::setNext(int x)
{
	next=x;
}
