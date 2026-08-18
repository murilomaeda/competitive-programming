#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int a,b; cin >> a >> b;

	a = a%30;


	double h,m; h = a; m = b;

	if(h/30 == m/360) cout << "yes\n";
	else cout << "no\n";
}