#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 0x3f3f3f3f3f3f3f3f;

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,X; cin >> N >> X;

	vector<pair<int,int>> eventos; eventos.reserve(2*N + 1);
	for(int i = 1; i <= N; i++)
	{
		int s,d; cin >> s >> d;
		eventos.push_back({s,0});
		eventos.push_back({s+d,1});
	}

	sort(eventos.begin(),eventos.end());

	int lim = eventos.back().first + 1;
	queue<pair<int,int>> aux;
	for(auto x : eventos) aux.push(x);

	int resp = INF;
	int tempo = INF;
	for(int i = 0; i <= 480; i++)
	{
		int cur = i;
		queue<pair<int,int>> q = aux;
		int count = 0;
		while(cur < lim and !q.empty())
		{
			// cerr << q.front().first << "\n";
			while(!q.empty() and cur > q.front().first) q.pop();
			if(cur == q.front().first and q.front().second == 0) q.pop();

			if(!q.empty() and q.front().second == 1){count += (q.front().first - cur)/X + 1;}
			if(!q.empty()) 
			{
				if(q.front().second == 0) 
				{
					if(q.front().first - cur < X) cur += X;
					else if((q.front().first - cur)%X == 0) cur  = q.front().first;
					else cur += ((q.front().first - cur)/X + 1)*X;
				}
				else
				{
					cur += ((q.front().first - cur)/X + 1)*X;
				}
			}
		}

		if(count <= resp)
		{
			if(resp == count) tempo = min(tempo,i);
			else tempo = i; 
			resp = count;
		}

		// cerr << i << " " << count << "\n";
	}

	cout << tempo << " " << resp << "\n";
}