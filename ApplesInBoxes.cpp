#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

void solve()
{
	int N,K; cin >> N >> K;

	vector<int> v(N);
	int menor = INF, maior = 0, sum = 0, nmax = 0, nmin = 0;
	for(int &x : v) {cin >> x; menor = min(menor,x); maior = max(maior,x); sum += x;}

	if(maior - menor > K + 1) cout << "Jerry\n";
	else if(sum % 2 == 1) cout << "Tom\n";
	else cout << "Jerry\n";
}

int main()
{
	int T; cin >> T;

	while(T--)
		solve();
}