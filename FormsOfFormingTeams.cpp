#include<bits/stdc++.h>
using namespace std;

#define int long long
const int MAX = 2e5+10;
const int MOD = 998244353;
# pragma GCC optimize("Ofast")
// Auto explicativo
# pragma GCC optimize ("unroll-loops")
// Vetorizacao
# pragma GCC target ("avx2")

int add(int a, int b){
	return (a+b)%MOD;
}

int sub(int a, int b){
	return (a-b+MOD)%MOD;
}

int mult(int a, int b){
	return (a*b)%MOD;
}

int exp(int b, int e){
	if(e==0) return 1;
	if(e==1) return b;
	int aux = exp(b, e/2);
	if(e%2) return mult(mult(aux, aux), b);
	else return mult(aux, aux);
}

int N;
vector<int> g[MAX];
vector<int> gi[MAX];

int vis[MAX];
stack<int> S;
int comp[MAX];
int sz[MAX];

void dfs(int k)
{
    vis[k] = 1;
    for(int i = 0; i < (int) g[k].size(); i++)
        if(!vis[g[k][i]]) dfs(g[k][i]);
    S.push(k);
}

void scc(int k, int c) {
    vis[k] = 1;
    comp[k] = c;
    sz[c]++;

    for(int i = 0; i < (int) gi[k].size(); i++)
        if(!vis[gi[k][i]]) scc(gi[k][i],c);
}


void kosaraju()
{
    for(int i = 1; i <= N; i++) vis[i] = 0;
    for(int i = 1; i <= N; i++) if(!vis[i]) dfs(i);

    for(int i = 1; i <= N; i++) vis[i] = 0;

    while(S.size()) {
        int u = S.top();
        S.pop();
        if(!vis[u]) scc(u,u);
    }
}

void zera(){
	for(int i=1; i<=N; ++i)
	{
		comp[i] = -1;
		sz[i] = 0;
		g[i].clear();
		gi[i].clear();
	}
}

//indice aponta pra 
int solve(int N, vector<int> &p, int pot){
	for(int i=1; i<=N; ++i){
		if(p[i] + pot > N) continue; 
		g[p[i]].push_back(p[p[i]+pot]);
		gi[p[p[i]+pot]].push_back(p[i]);

		// cerr << p[i] << " " << p[p[i]+pot] << "||\n";
	}


	

	kosaraju();
	int q = 0;
	for(int i=1; i<=N; ++i){
		if((i==comp[i] and sz[i] >= 2) or (!g[i].empty() and g[i][0] == i)) q++;
	}

	zera();

	// cerr << q << "||\n";
	// cerr << "-----------\n";

	return sub(exp(2, q), 1);
}

int32_t main()
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);

	cin >> N;
	vector<int> p(N + 1);
	for(int i=1; i<=N; ++i){
		cin >> p[i];
	}

	int resp = 0;
	for(int i=0; i<N; ++i){
		resp = add(resp, solve(N, p, i));
	}

	cout << resp << "\n";
}