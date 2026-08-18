#include<bits/stdc++.h>
using namespace std;

int main()
{
	for(int i = 1; i <= 100000; i++)
	{

		bool found = false;
		for(int k = 0; 4*k <= i; k++)
		{
			if((i - 4*k)%3 == 0)
			{
				found = true;
			}
		}
		if(!found) cout << i << "||\n";
	}
}
