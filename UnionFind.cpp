#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;
int pai[MAXN],sz[MAXN];

int find(int v)
{
	if(pai[v] == v) return v;
	return pai[v] = find(pai[v]);
}

void un(int a, int b)
{
	a = find(a);
	b = find(b);

	if(a == b) return; 

	if(sz[a] < sz[b]) swap(a,b);

	pai[b] = a;
	sz[a] += sz[b];
}

int main()
{
	for(int i = 1; i <= N; i++)
	{
		pai[i] = i
		sz[i] = 1;
	}
}