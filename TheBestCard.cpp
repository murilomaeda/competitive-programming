#include<bits/stdc++.h>
using namespace std;
const int MAX = 2e5 + 10;

int divi [ MAX ];
 void crivo ( int lim ) {
 for ( int i = 1; i <= lim ; i ++) divi [ i ] = 1;
 for ( int i = 2; i <= lim ; i ++) if ( divi [ i ] == 1)
 for ( int j = i ; j <= lim ; j += i ) divi [ j ] = i ;
 }


void solve()
{
	int N; cin >> N;

	if(divi[N + 1] == N + 1) {cout << "YES\n"; return;}
	cout << "NO\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	crivo(MAX - 1);
	int T; cin >> T;
	while(T--)
		solve();

}