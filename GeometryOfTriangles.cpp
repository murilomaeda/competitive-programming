#include<bits/stdc++.h>
using namespace std;
typedef double ld;

const ld DINF = 1e18;
const ld pi = acos(-1.0);
const ld eps = 1e-9;
#define sq(x) ((x)*(x))

bool eq(ld a, ld b)
{
	return abs(a - b) <= eps;
}

struct pt {
	ld x,y;

	pt(ld x_ = 0, ld y_ = 0) : x(x_), y(y_) {}

	bool operator < (const pt p) const {
		if(!eq(x,p.x)) return x < p.x;
		if(!eq(y,p.y)) return y < p.y;
		return 0;
	}

	pt operator + (const pt p) const {return pt(x + p.x, y + p.y);}
	pt operator - (const pt p) const {return pt(x - p.x, y - p.y);}
	pt operator * (const ld c) const {return pt(x*c, y*c);}
	pt operator / (const ld c) const {return pt(x/c,y/c);}
	ld operator * (const pt p) const {return x*p.x + y*p.y;}
	ld operator ^ (const pt p) const {return x*p.y - y*p.x;}
};

ld sarea(pt p, pt q, pt r)
{
	return ((q - p)^(r - q))/2;
}


const int MAXN = 1e5 + 10;
vector<int> grafo[MAXN];
ld w[MAXN], dp[MAXN][2];

void dfs(int v, int p)
{
	if(grafo[v].size() < 3)
	{
		dp[v][0] = DINF;
	}
	dp[v][1] = w[v];

	for(int viz : grafo[v])
	{
		if(viz == p) continue;

		dfs(viz,v);

		if(grafo[v].size() == 3)
		{
			dp[v][0] += dp[viz][1];
		}

		dp[v][1] += min(dp[viz][0], dp[viz][1]);
	}
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	map<pair<pt,pt>,int> marc;
	for(int i = 1; i <= N; i++)
	{
		int a,b,c,d,e,f; cin >> a >> b >> c >> d >> e >> f;
		pt a1 = pt(a,b);
		pt a2 = pt(c,d);
		pt a3 = pt(e,f);



		w[i] = abs(sarea(a1,a2,a3));

		pair<pt,pt> par = {min(a1,a2),max(a1,a2)};
		if(marc[par] == 0) marc[par] = i;
		else
		{
			grafo[i].push_back(marc[par]);
			grafo[marc[par]].push_back(i);
		}

		par = {min(a1,a3),max(a1,a3)};
		if(marc[par] == 0) marc[par] = i;
		else
		{
			grafo[i].push_back(marc[par]);
			grafo[marc[par]].push_back(i);
		}

		par = {min(a3,a2),max(a3,a2)};
		if(marc[par] == 0) marc[par] = i;
		else
		{
			grafo[i].push_back(marc[par]);
			grafo[marc[par]].push_back(i);
		}
	}

	dfs(1,1);
	ld resp;
	if(grafo[1].size() == 3) resp = min(dp[1][0],dp[1][1]);
	else resp = dp[1][1];
	cout << fixed << setprecision(1) << resp << "\n";
}