#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	//The stack is just like a stack in real life, so the first thing you put in is the last one to go out
	stack<int> s;

	for(int i = 1; i <= 10; i++)
	{
		//To put elements in the stack we use .push()
		s.push(i);
	}

	//The only element we can access is the one in the top
	cout << "Element on the top of the stack: " << s.top() << "\n";

	//To take elements out of the stack?
	//s.empty() returns true if the stack is empty
	while(!s.empty())
	{
		//To take out elements, we use s.pop()
		cout << s.top() << "\n";
		s.pop();
	}

	//The queue (fila em português) works just like a queue in real life, the first one in is the first one out
	queue<int> q;

	for(int i = 1; i <= 10; i++)
	{
		//To put elements in the stack we use .push()
		q.push(i);
	}

	//The only element we can access is the one in the front
	cout << "Element on front of the queue: " << q.front() << "\n";

	//To take elements out of the stack?
	//s.empty() returns true if the stack is empty
	while(!q.empty())
	{
		//To take out elements, we use s.pop()
		cout << q.front() << "\n";
		q.pop();
	}
}