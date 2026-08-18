#include<bits/stdc++.h>
#define double long double
using namespace std;
const int MAXN = 1e5 + 10;

double prob[MAXN], probComp[MAXN];
vector<int> grafo[MAXN], rev[MAXN];
vector<int> order;
int marc[MAXN][2], cp[MAXN], ehPai[MAXN];
void dfs(int v)
{
	marc[v][0] = 1;

	for(int viz : grafo[v])
	{
		if(marc[viz][0]) continue;
		dfs(viz);
	}

	order.push_back(v);
}

void comp(int v, int pintoGigantesco)
{
	cp[v] = pintoGigantesco;
	marc[v][1] = 1;
	probComp[pintoGigantesco] *= (1.0 - prob[v]);
	// cerr << pintoGigantesco << " " << (1.0 - prob[v]) << "||\n";
	for(int viz : rev[v])
	{
		if(marc[viz][1])
		{
			if(cp[viz] != pintoGigantesco) ehPai[pintoGigantesco] = 0;
			continue;
		}

		comp(viz,pintoGigantesco);
	}
}

int cnt = 1;
void Kosaraju(int N)
{
	for(int i = 1; i <= N; i++)
	{
		ehPai[i] = 1;
		probComp[i] = 1.0;
	}

	for(int i = 1; i <= N; i++)
		if(!marc[i][0]) dfs(i);

	reverse(order.begin(),order.end());

	for(int v : order)
		if(!marc[v][1]) comp(v,cnt++);
}


int main()
{
	int N,M; cin >> N >> M;

	for(int i = 1; i <= N; i++) cin >> prob[i];

	for(int i = 1; i <= M; i++)
	{
		int a,b; cin >> a >> b;
		grafo[b].push_back(a);
		rev[a].push_back(b);
	}

	Kosaraju(N);
	double resp = 2;
	for(int i = 1; i < cnt; i++)
	{
		if(ehPai[i]) resp = min(resp,probComp[i]);
	}

	cout << fixed << setprecision(20);
	cout << resp << "\n";
}