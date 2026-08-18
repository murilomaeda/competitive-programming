#include<bits/stdc++.h>
#define int long long
using namespace std;
map<pair<int,int>,bool> marcR;
map<vector<int>,int> marc;
/*
0 - empate
1 - acabou
*/
vector<int> v(9);
int ended()
{
	for(int i = 0; i <= 6; i += 3)
	{
		if(v[i] != 0 and v[i] == v[i + 1] and v[i] == v[i + 2]) return 1;
	}

	for(int i = 0; i <= 2; i++)
	{
		if(v[i] != 0 and v[i] == v[i + 3] and v[i] == v[i + 6]) return 1;
	}

	if(v[2] != 0 and v[4] == v[2] and v[6] == v[2]) return 1;
	if(v[0] != 0 and v[4] == v[0] and v[8] == v[0]) return 1;

	int cnt = 0;
	for(int x : v) cnt += (x == 0);
	if(cnt == 0) return 0;
	return -1;
}

/*
0 empate
1 vencedora
2 perdedora
*/
int dfs()
{
	int aux = ended();
	if(aux == 0) {marc[v] = 0; return marc[v];}
	if(aux == 1) {marc[v] = 2; return marc[v];}
	int cnt = 0;
	for(int x : v) if(x != 0) cnt++;
	bool perd = true;
	bool venc = false;	
	bool entrou = false;
	for(int i = 0; i < v.size(); i++)
	{
		if(v[i] == 0)
		{
			bool valid = true;
			for(int j = 0; j < v.size(); j++)
			{
				if(v[j] == 0 and marcR[{j,i}]) valid = false;
			}
			if(valid)
			{
				entrou = true;
				v[i] = (cnt%2 + 1);
				int state;
				if(marc.find(v) != marc.end()) state = marc[v];
				else state = dfs();
				if(state != 1) perd = false;
				if(state == 2) venc = true;
				v[i] = 0;
			}
		}
	}
	if(!entrou) perd = false;
	if(!perd and !venc) marc[v] = 0;
	if(venc) marc[v] = 1;
	if(perd) marc[v] = 2;
	return marc[v];
}


int32_t main()
{
	int N; cin >> N;

	for(int i = 1; i <= N; i++)
	{
		int a,b; cin >> a >> b;
		a--;
		b--;
		marcR[{a,b}] = true;
	}

	int resp = dfs();

	if(resp == 0) cout << "E\n";
	else if(resp == 1) cout << "X\n";
	else cout << "O\n";
}