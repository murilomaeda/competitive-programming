#include<bits/stdc++.h>
using namespace std;

int read(string s)
{
	int resp = 0;
	int pot = 1;
	for(int i = 0; i < s.size() - 2; i++) pot *= 10;
	for(int i = 0; i < s.size(); i++)
	{
		if(s[i] == '.') continue;
		resp += (s[i] - '0')*pot;
		// cerr << (s[i] - '0')* << "||\n";
		pot/=10;
	}
	return resp;
}

int main()
{
	int N; cin >> N;

	vector<int> v(N + 1);
	int resp = 0;
	cout << fixed << setprecision(2);
	for(int i = 1; i <= N; i++)
	{
		string s; cin >> s;
		v[i] = read(s);
		resp += v[i];
		// cerr << v[i] << "||\n"; 
	}

	vector<int> cnt(2);
	for(int i = 1; i <= N; i++)
	{
		if((int)v[i]%5 == 1) resp--;
		if((int)v[i]%5 == 2) resp -= 2;
		if((int)v[i]%5 == 3) cnt[0]++;
		if((int)v[i]%5 == 4) cnt[1]++; 
	}

	// cerr << cnt[0] << " " << cnt[1] << "||\n";
	while(cnt[0] >= 1 && cnt[1] >= 1) {resp -= 2; cnt[0]--; cnt[1]--;}
	resp -= cnt[0]/2;
	resp -= 2*(cnt[1]/3);

	cout << (double) resp/ 100.0 << "\n";
}