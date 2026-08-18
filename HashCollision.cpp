#include<bits/stdc++.h>
using namespace std;

int query(int c, int r)
{
	cout << "? " << c << " " << r << endl;
	int resp; cin >> resp;
	return resp;
}

int main()
{
	int N; cin >> N;
	int x = query(N,N);

	int fim = query(N,x);
	if(fim != N)
	{
		int outro = query(N - fim,x);
		cout << "! " << outro << " " << fim << endl; 
	}
	else
	{
		cout << "! " << N << " " << x << endl;
	}
	
}