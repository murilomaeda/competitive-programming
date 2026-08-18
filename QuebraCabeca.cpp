#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5+10;
pair<char, int> v[MAXN];
int main()
{
	int n;
	scanf("%d",&n);
	for(int i=0;i<n;i++)
	{
		int e,d;
		char c;
		scanf("%d %c %d",&e,&c,&d);
		v[e] = make_pair(c,d);
	}
	int cont = n;
	int cur = 0;
	while(cont--)
	{
		printf("%c", v[cur].first);
		int aux = v[cur].second;
		cur = aux;
	}
}
