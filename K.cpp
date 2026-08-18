#include<bits/stdc++.h>
using namespace std;

int32_t main(){
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	double r, c; cin >> r >> c;
	cout << setprecision(10) << fixed;
	double resp = 100*(r-c)*(r-c)/(r*r);
	cout << resp << "\n";
}