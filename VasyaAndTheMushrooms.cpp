#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	int N; cin >> N;
	vector<int> cima(N + 2), baixo(N + 2);
	for(int i = 1; i <= N; i++) cin >> cima[i];
	for(int i = 1; i <= N; i++) cin >> baixo[i];

	vector<int> psumC(N + 2), ppsumC(N + 2);
	vector<int> psumB(N + 2), ppsumB(N + 2);
	vector<int> prepsumC(N + 2), preppsumC(N + 2);
	vector<int> prepsumB(N + 2), preppsumB(N + 2);

	for(int i = N; i >= 0; i--)
	{
		psumC[i] = psumC[i + 1] + cima[i]; ppsumC[i] = ppsumC[i + 1] + psumC[i];
		psumB[i] = psumB[i + 1] + baixo[i]; ppsumB[i] = ppsumB[i + 1] + psumB[i];

		preppsumC[i] = preppsumC[i + 1] + (N - i + 1)*cima[i];
		preppsumB[i] = preppsumB[i + 1] + (N - i + 1)*baixo[i];
	}


	for(int i = 1; i <= N; i++)
	{
		prepsumC[i] = prepsumC[i - 1] + cima[i];
		prepsumB[i] = prepsumB[i - 1] + baixo[i];

	}

	int mx = 0;
	int cur = 0;
	for(int i = 1; i <= N; i++)
	{
		if(i%2 == 1) mx = max(mx,cur + ppsumC[i] + (prepsumC[N] - prepsumC[i - 1])*(2*i - 2 - 1) + preppsumB[i] + (2*N - 1 - (N - i + 1))*(prepsumB[N] - prepsumB[i - 1]));
		else mx = max(mx,cur + ppsumB[i] + (prepsumB[N] - prepsumB[i - 1])*(2*i - 2 - 1) + preppsumC[i] + (2*N - 1 - (N - i + 1))*(prepsumC[N] - prepsumC[i - 1]));

		if(i%2 == 1) cur += baixo[i]*(2*i - 1), cur += cima[i]*(2*i - 2);
		else cur += cima[i]*(2*i - 1), cur += baixo[i]*(2*i - 2);

		// cerr << i << " " << mx << "||\n";
	}
	mx = max(mx,cur);


	cout << mx << "\n";
}