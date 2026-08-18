#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1),marc(N + 1),soma(N + 1);
	for(int i = 1; i <= N; i++)  cin >> v[i];
	int resp = 0;
	set<pair<int,int>> atualiza;
	for(int i = 1; i <= N; i++)
	{
		int ant = v[(i + N - 2)%N + 1];
		int prox = v[i%N + 1];

		if((v[i] < ant and v[i] < prox) or (v[i] > ant and v[i] > prox))
		{
			marc[i] = 1;
		}
	}

	for(int i = 1; i <= N; i++)
	{
		int ant = (i + N - 2)%N + 1;
		int prox = i%N + 1;

		soma[i] = marc[ant] + marc[prox];
		if(marc[i] == 1)
		{
			atualiza.insert({-soma[i],i});
			// cerr << i << " " << soma[i] << "||\n";
		}
	}

	while(!atualiza.empty())
	{
		int cur = atualiza.begin() -> second;
		// cerr << cur << " " << soma[cur] << " ";
		atualiza.erase(atualiza.begin());

		int ant = (cur + N - 2)%N + 1;
		int prox = cur%N + 1;

		if(v[cur] < v[ant]) 
		{
			int target = min(v[ant],v[prox]);
			// cerr << "Vizinhos do " << cur << " " << v[ant] << " " << v[prox] << " " << v[cur] << "||\n";
			resp += abs(v[cur] - target);
			v[cur] = target;
			if(v[ant] == target) atualiza.erase({-soma[ant],ant});
			if(v[prox] == target) atualiza.erase({-soma[prox],prox});
		}
		else
		{
			int target = max(v[ant],v[prox]);
			// cerr << "Vizinhos do " << cur << " " << v[ant] << " " << v[prox] << " " << v[cur] << "||\n";
			resp += abs(v[cur] - target);
			v[cur] = target;
			if(v[ant] == target) atualiza.erase({-soma[ant],ant});
			if(v[prox] == target) atualiza.erase({-soma[prox],prox});
		}
		// cerr << v[cur] << "||\n"; 
	}

	cout << resp << "\n";

}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}