#include<bits/stdc++.h>
#define int long long
using namespace std;
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,Q; cin >> N >> Q;
	vector<int> v(N + 1);
	vector<int> psum2(N + 1), psumO(N + 1), psum1(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		psum2[i] = psum2[i - 1] + ((__builtin_popcount(v[i]) == 1 && v[i] != 1) ? v[i] : 0);
		psumO[i] = psumO[i - 1] + ((v[i]%2 == 1 && v[i] != 1) ? v[i] : 0);
		psum1[i] = psum1[i - 1] + (v[i] == 1); 
	}

	while(Q--)
	{
		int l,r; cin >> l >> r;

		int qtd = psum1[r] - psum1[l - 1];
		int A = psum2[r] - psum2[l - 1] + (qtd + 1)/2;
		int B = psumO[r] - psumO[l - 1] + qtd/2;

		if(A > B) cout << "A\n";
		else if(A < B) cout << "B\n";
		else cout << "E\n";
	}
}