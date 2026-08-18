#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);


	//Vector -> basically an array that has no pre-defined size
	//It starts empty and I can add new elements to the end of it
	vector<int> v;

	//To add elements:
	v.push_back(5);
	v.push_back(6);
	
	//If we want to put N variables in a vector
	int N; cin >> N;
	vector<int> v2;
	for(int i = 0; i < N; i++)
	{
		int aux; cin >> aux;
		v2.push_back(aux);
	}

	//We can get how many elements it has with v.size()
	for(int i = 0; i < v.size(); i++)
		//To access an element it is just like an array
		cout << v[i] << " ";
	cout << "\n";
	//We can delete elements from the back
	v.pop_back();

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	//Map -> it allows you to associate a certain key to a value
	//The type in the left is the type of the key and the type on the right is the type of the value
	map<string,int> price;

	price["bola"] = 10;
	price["carro"] = 100;
	price["raquete"] = 50;

	//It works just like an array, but you can put variables of any type in the address
	

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


	//Set -> it stores numbers, without repetition and in order
	//But we can't access any house, like in an array or vector
	set<int> numbers;

	numbers.insert(10);
	numbers.insert(7);
	numbers.insert(4);
	numbers.insert(10);
	numbers.insert(1);
	numbers.insert(1);

	//But, we can access the beggining and the end
	//Remember that the .begin() and .end() are pointers (they point to an address in the computer's memory), so we need to use * to get the value stored there
	cout << *numbers.begin() << " " << *(--numbers.end()) << "\n";

	//We can also erase elements

	//This erases the number
	numbers.erase(1);

	//This erases that pointer
	numbers.erase(numbers.begin());

	//We can also know how many elements are in a set
	cout << numbers.size() << "\n";

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	//You put in a pair two types of variable
	pair<int,int> aux;

	//To access the variables in it, you do:
	cout << aux.first << " " << aux.second;

	//It is like a variable type, so you can do vector of pairs, array of pairs, map of pair, etc	
	pair<int,int> posicoes[100];


}