#include<bits/stdc++.h>
using namespace std;

bool eq(vector<int>& a, vector<int>& b)
{
	for(int i = 0; i < a.size(); i++)
	{
		if(a[i] != b[i]) return false;
	}
	return true;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M; cin >> M >> N;
	int L; cin >> L;
	vector<int> init(N + 1);

	for(int i = 1; i <= L; i++)
	{
		int x; cin >> x;
		init[x] = 1;
	}

	vector<vector<int>> switches(M + 1, vector<int>(N + 1));
	vector<vector<int>> psum(2*M + 1, vector<int>(N+ 1));

	for(int i = 1; i <= M; i++)
	{
		int K; cin >> K;
		

		for(int j = 1; j <= K; j++)
		{
			int x; cin >> x;
			switches[i][x] = 1;
		}

		for(int j = 1; j <= N; j++)
		{
			psum[i][j] = psum[i - 1][j] ^ switches[i][j];
			// cerr << psum[i][j] << " ";
		}
		// cerr << "\n";
	}

	for(int i = M + 1; i <= 2*M; i++)
	{
		for(int j = 1; j <= N; j++)
		{
			psum[i][j] = psum[i - 1][j] ^ switches[i - M][j];
		}
	}


	int resp = 3*M;
	for(int i = 1; i <= M; i++)
	{
		if(eq(init,psum[i])) resp = min(resp,i);
		if(eq(init,psum[i + M])) resp = min(resp,i + M);
	}

	if(resp == 3*M) cout << "-1\n";
	else cout << resp << "\n";
}