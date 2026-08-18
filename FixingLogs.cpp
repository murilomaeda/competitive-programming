#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;
	vector<int> a(N + 1), b(N + 1);
	int sumA = 0, sumB = 0;
	for(int i = 1; i <= N; i++)
	{
		cin >> a[i] >> b[i];
		sumA += a[i];
		sumB += b[i];
	}
	int curA = sumA, curB = sumB;

	for(int i = 1; i <= N; i++)
	{
		if(a[i] > sumB - b[i])
		{
			sumA -= a[i];
			a[i] -= a[i] - (sumB - b[i]);
			sumA += a[i];
		}

		if(b[i] > sumA - a[i])
		{
			sumB -= b[i];
			b[i] -= b[i] - (sumA - a[i]);
			sumB += b[i];
		}
	}

	for(int i = 1; i <= N; i++)
	{
		if(sumA < sumB)
		{
			int aux = min({sumB - sumA, sumB - b[i] - a[i],sumA - a[i] - b[i]});
			a[i] += aux;
			sumA += aux;
		}
		else if(sumA > sumB)
		{
			int aux = min(sumA - sumB,a[i]);
			a[i] -= aux;
			sumA -= aux;
		}
	}

	for(int i = 1; i <= N; i++)
	{
		if(sumA > sumB)
		{
			int aux = min({sumA - sumB, sumB - b[i] - a[i],sumA - a[i] - b[i]});
			b[i] += aux;
			sumB += aux;
		}
		else if(sumA < sumB)
		{
			int aux = min(sumB - sumA,b[i]);
			b[i] -= aux;
			sumB -= aux;
		}
	}

	cout << abs(sumA - curA) + abs(sumB - curB) << "\n";
}