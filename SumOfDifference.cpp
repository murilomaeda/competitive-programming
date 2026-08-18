#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;

int v[MAXN];
int psum[MAXN];

int32_t main()
{
	int N; cin >> N;
	// int v[N + 1];
	for(int i = 1; i <= N; i++)
		cin >> v[i];

	sort(v + 1, (v + N + 1));

	// int psum[N + 1];

	for(int i = 1; i <= N; i++)
	{
		psum[i] = psum[i - 1] + v[i];
	}

	int resp = 0;
	for(int i = 2; i <= N; i++)
	{
		resp += v[i]*(i - 1) - psum[i - 1];
	}

	cout << resp << "\n";
}