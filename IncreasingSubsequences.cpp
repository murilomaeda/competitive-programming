#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e9;

void solve()
{
	int X; cin >> X;
	// X--;

	int last = 0;
	queue<int> v;
	vector<int> resp;

	for(int i = 1; i <= log2((long double) X); i++)
	{
		v.push(i);
	}

	last = INF;
	int jah = 0;
	for(int i = 0; i < (int) log2((long double)X); i++)
	{
		if((1LL << i) & X) 
		{
			while(jah < i)
			{
				resp.push_back(v.front());
				v.pop();
				jah++;
			}
			resp.push_back(last--);
		}
	}

	while(!v.empty()) 
	{
		resp.push_back(v.front());
		v.pop();
	}

	cout << resp.size() << "\n";
	for(int x : resp) cout << x << " ";
	cout << "\n";

	// cerr << fixed << setprecision(10) << log2(X) << "\n";
}


int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}