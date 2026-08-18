#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
	int N,M; cin >> N >> M;

	vector<int> v(N + 1), psum(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
	}

	sort(v.begin() + 1, v.end());

	for(int i = 1; i <= N; i++)
	{
		psum[i] = psum[i - 1] + v[i];
	}

	int resp = 0;
	for(int i = N; i >= 1 && M > 0; i--)
	{
		if(M < (2*(i - 1) + 1))
		{
			resp += v[i]*v[i];
			cerr << v[i] << " " << v[i] << "\n";
			M--;
			for(int j = i - 1; j >= 1 && M > 0; j--)
			{
				resp += 2*(v[i]*v[j]);
				cerr << v[i] << " " << v[j] << " 2x \n";
				M -= 2;
			}
		}
		else
		{
			resp += v[i]*v[i];
			M--;
			resp += 2*v[i]*psum[i - 1];
			M -= 2*(i - 1);
		}
	}

	cout << resp << "\n";

}