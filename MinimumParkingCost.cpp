#include<bits/stdc++.h>
using namespace std;
#define INF 0x3f3f3f3f

double exp(double a, int b)
{
	if(b == 0) return 1;

	double aux = exp(a,b/2);
	if(b%2) return (aux*aux*a);
	else return aux*aux;
}

double calc(double p, int id, int d, int N)
{
	double ex = 0;

	for(int i = 0; i <= 100; i++)
	{
		ex += p*exp(1 - p,i)*((id + N*i) + d);
	}

	return ex;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	vector<int> dist(N + 1);
	for(int i = 1; i <= N; i++) cin >> dist[i];

	vector<double> prob(N + 1);
	for(int i = 1; i <= N; i++) cin >> prob[i];

	double resp = INF;

	for(int i = 1; i <= N; i++)
	{
		resp = min(resp,calc(prob[i],i-1,dist[i],N));
	}

	cout << fixed << setprecision(7) << resp << "\n";
}