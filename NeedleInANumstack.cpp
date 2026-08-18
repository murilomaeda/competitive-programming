#include<bits/stdc++.h>
using namespace std;

map<int,int> marc;

int query(int x)
{
	if(marc[x]) return marc[x];
	cout << "? " << x << "\n";
	int resp; cin >> resp;
	marc[x] = resp;
	return resp;
}

void solve()
{
	marc.clear();
	int N,K; cin >> N >> K;

	vector<int> p1,p2; p1.push_back(0); p2.push_back(0);

	for(int i = 1; i <= K; i++) p1.push_back(query(i));

	for(int i = N - K - (N - K*(N/K)) + 1; i <= N -  (N - K*(N/K)); i++) p2.push_back(query(i));

	int different = -1;
	for(int i = 1; i <= K; i++) if(p1[i] != p2[i]) {different = i; break;}

	//Caso que é tudo igual e só tem uma opção de como fazer 
	if(N%K == 0 && N/K == 2) {cout <<"! " << K << " " << K << "\n"; return;}

	//É tudo igual, mas não é o caso especial -> não dá pra fazer
	if(different == -1) {cout << "! -1\n"; return;}

	int ini = 0, fim = N/K - 1;

	// cerr << different << "||\n";

	while(ini < fim)
	{
		int m = (ini + fim + 1)/2;
		if(query(m*K + different) == p1[different]) ini = m;
		else fim = m - 1;
	}

	int extra = 0;
	int isValid = 0;
	int validRight = 0;

	for(int i = (ini + 1)*K + different; i >= ini*K + different; i--)
	{
		int cur = query(i);
		int id = (i - ini*K)%K == 0 ? K : (i - ini*K)%K;

		if(cur != p2[id]) {validRight = (ini + 1)*K + different - i - 1; break;}
	}

	for(int i = ini*K + different; i <= (ini + 1)*K + different; i++)
	{
		int cur = query(i);
		int id = (i - ini*K)%K == 0 ? K : (i - ini*K)%K;
		// cerr << "Pref: " << i << " " << id << " " << cur << "||\n";
		if(cur != p1[id]) {extra = i - ini*K - different - 1; break;}
	}
	// cerr << "Ini: " << ini << "||\n";
	// cerr << extra << " " << validRight << "||\n";

	if(ini != 0 && ini != N/K - 2 && extra + validRight >= K) cout << "! -1\n";
	else if(ini == 0 && extra + validRight >= K && extra + different >= K) cout << "! -1\n";
	else if(ini == N/K - 2 && N%K == 0 && extra + validRight >= K && validRight >= different) cout << "! -1\n";
	else if(ini == 0 && extra + validRight >= K ) cout <<"! " <<  K << " " << N - K << "\n";
	else if(ini == N/K - 2 && N%K == 0 && extra + validRight >= K) cout << "! " << N - K << " " << K << "\n";
	else cout << "! " << (ini)*K + different + extra << " " << N - ((ini)*K + extra + different) << "\n"; 
}


int main()
{
	int T; cin >> T;

	while(T--)
		solve();
}