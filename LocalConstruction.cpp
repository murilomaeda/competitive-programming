#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;
vector<int> grafo[MAXN];

void solve()
{
	int N; cin >> N;

	vector<pair<int,int>> v(N + 1);
	vector<int> marc(N + 1), inGrau(N + 1);
	for(int i = 1; i <= N; i++) {cin >> v[i].first; v[i].second = i;}

	for(int i = 1; i <= 18; i++)
	{
		queue<int> aux;
		for(int j = 1; j < v.size(); j++) {marc[j] = 0; if(v[j].first != i) aux.push(j);}

		while(!aux.empty())
		{
			int cur = aux.front(); aux.pop();
			int id = v[cur].second;
			marc[cur] = 1;
			if(cur != 1 && v[cur - 1].first == i && !marc[cur - 1])
			{
				if(i%2 == 1) {grafo[id].push_back(v[cur - 1].second); inGrau[v[cur - 1].second]++;}
				else {grafo[v[cur - 1].second].push_back(id); inGrau[id]++;}

				aux.push(cur - 1);
			}

			if(cur != v.size() - 1 && v[cur + 1].first == i && !marc[cur + 1])
			{
				if(i%2 == 1) {grafo[id].push_back(v[cur + 1].second); inGrau[v[cur + 1].second]++;}
				else {grafo[v[cur + 1].second].push_back(id); inGrau[id]++;}

				aux.push(cur + 1);
			}
		}

		vector<pair<int,int>> v2; v2.push_back({0,0});
		for(int j = 1; j < v.size(); j++) if(v[j].first != i) v2.push_back(v[j]);

		v = v2;
	}

	queue<int> aux;
	queue<int> disp;
	for(int i = 1; i <= N; i++) {disp.push(i); if(inGrau[i] == 0) {aux.push(i);}}

	vector<int> resp(N + 1);
	while(!aux.empty())
	{
		int cur = aux.front(); aux.pop();

		resp[cur] = disp.front(); disp.pop();

		for(int viz : grafo[cur]) {inGrau[viz]--; if(inGrau[viz] == 0) {aux.push(viz);}}
	}

	for(int i = 1; i <= N; i++) {grafo[i].clear(); cout << resp[i] << " ";}
	cout << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}