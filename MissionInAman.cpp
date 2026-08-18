#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

int marc[MAXN];
int rev[MAXN];

int main()
{
	cin.tie(0)->sync_with_stdio(0);


	int N,M,Q; cin >> N >> M >> Q;

	int ocupadas = 0;
	for(int i = 1; i <= N; i++)
	{
		cin >> rev[i];
		if(marc[rev[i]] == 0) ocupadas++;
		marc[rev[i]]++;
	}

	for(int i = 1; i <= Q; i++)
	{
		int a,b; cin >> a >> b;

		if(marc[rev[a]] == 1) ocupadas--;
		if(marc[b] == 0) ocupadas++;

		marc[rev[a]]--;
		rev[a] = b;
		marc[b]++;
		cout << M - ocupadas << "\n";
	}

}