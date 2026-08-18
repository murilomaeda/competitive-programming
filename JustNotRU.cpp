#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e6 + 10;
vector<int> primes;
int marc[MAXN];

void crivo(int N)
{
	for(int i = 2; i <= N; i++)
	{
		if(marc[i]) continue;
		primes.push_back(i);

		for(int j = i; j < MAXN; j += i)
			marc[j] = 1;
	}
}

int main()
{
	int N; cin >> N;

	crivo(N);

	cout << primes.size() << "\n";
}