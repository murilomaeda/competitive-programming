#include<bits/stdc++.h>
#define int long long
using namespace std;
const int zero = 7e10;

int fslow(int ini, int days)
{	
	if(days == 0)
	{
		ini = (ini + 2)%7;
		if(ini == 5) return 32;
		else if(ini == 6) return 31;
		return 30;
	}
	while(days > 0)
	{
		ini = (ini+2)%7; days -= 30;

		if(ini == 5) {ini = 0; days -= 2;}
		else if(ini == 6) {ini = 0; days--;} 
	}

	return abs(days);
}

int ffast(int ini, int days)
{
	if(days < 1000) return fslow(ini,days);
	if(ini == 1) {ini = 0; days -= 62;}
	else if(ini == 3) {ini = 0; days -= 32;}

	return fslow(ini,days%91);
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	map<string,int> week;
	week["Mon"] = 0;
	week["Tue"] = 1;
	week["Wed"] = 2;
	week["Thu"] = 3;
	week["Fri"] = 4;
	week["Sat"] = 5;
	week["Sun"] = 6;
	string day; cin >> day;
	int d = week[day];
	int N; cin >> N;

	vector<int> wday(N + 1);
	vector<int> v(N + 1);
	vector<int> takes(N + 1);
	int resp = 100;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];

		wday[i] = (d - v[i] + zero)%7;
		// cerr << wday[i] << "||\n";
		resp = min(resp,ffast(wday[i],v[i]));
	}

	cout << resp << "\n";




}