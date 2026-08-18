#include<bits/stdc++.h>
using namespace std;

typedef long long ll;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T> 
	using ord_set = tree<T , null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int32_t main()
{
	int N; cin >> N;

	vector<ll> A(N + 1), B(N + 1);

	for(int i = 1; i <= N; i++) cin >> A[i];

	for(int i = 1; i <= N; i++) cin >> B[i];

	int K,L; cin >> K >> L;

	ll resp = 0, score = 0;
	ord_set<pair<ll,ll>> back;
	back.insert({0,0});
	for(int i = 1; i <= K; i++)
	{
		score += A[i];
		back.insert({-B[i],i});
	}

	int cnt = 1;
	for(auto it : back)
	{
		if(cnt > L) break;

		score += -it.first;

		cnt++;
	}

	resp = score;
	// cerr << score << "||\n";

	for(int i = 0; i < K; i++)
	{
		int p = K - i;
		int b = N - i;

		score -= A[p];
		score += A[b];

		ll lim = back.find_by_order(L - 1) -> first; lim *= -1;
		if(B[p] >= lim)
		{
			score -= B[p];
			back.erase(make_pair(-B[p],p));
			score += (back.find_by_order(L - 1) -> first)*(-1LL);
		}
		else
			back.erase(make_pair(-B[p],p));

		// cerr << "Antes: " << score << "||\n";
		ll novo = back.find_by_order(L - 1) -> first; novo *= -1;
		if(B[b] > novo) 
		{
			score -= novo;
			score += B[b];
			// cerr << B[b] - novo << "||\n";
		}
		back.insert({-B[b],b});


		resp = max(resp,score);
		// cerr << score << " " << lim << " " << novo  << "||\n";
	}

	cout << resp << "\n";
}