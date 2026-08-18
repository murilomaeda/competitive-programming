#include<bits/stdc++.h>
#define int long  long
using namespace std;

struct request
{
	double d,p,c;
	pair<double,double> x;
	pair<double,double> y;

	request(double d = 0, double p = 0, double c = 0, pair<double,double> x = {0,0}, pair<double,double> y = {0,0}) : d(d), p(p), c(c), x(x), y(y) {}
};
const int MAXN = 1048576;
request v[30];
double dp[2*(1048576 + 10)];

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	for(int i = 0; i < N; i++)
	{
		int a,b,c,d,e,f,g; cin >> a >> b >> c >> d >> e >> f >> g;
		v[i] = request(a,b,c,{d,e},{f,g});
	}

	double resp = 0;
	for(int i = 1; i <= (1LL << (N + 1)); i++)
	{
		dp[i] = -1;
		for(int j = 0; j < N; j++)
		{
			if(i & (1LL << j))
			{
				int ant = i - (1LL << j);
				if(dp[ant] == -1) {continue;}
				double sumC = 0;
				for(int k = 0; k < N; k++)
				{
					if(i & (1LL << k))
					{
						sumC += v[k].c;
					}
				}

				if(sumC > v[j].d) {continue;}
				double yVal = 1;

				if(v[j].y.second != v[j].y.first) yVal = ((v[j].y.second - sumC)/(v[j].y.second - v[j].y.first));
				if(v[j].y.first > sumC) yVal = 1.0;
				if(v[j].y.second < sumC) yVal = 0.0;
				dp[i] = max(dp[i],dp[ant] + v[j].p + ((v[j].x.first + v[j].x.second)/(2.0))*yVal);
			}
		}
		// cerr << i << " " << dp[i] << "||\n";
		resp = max(resp,dp[i]);
	}

	cout << fixed << setprecision(8);
	cout << resp << "\n";
}