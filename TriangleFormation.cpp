#include<bits/stdc++.h>
#pragma GCC optimize("Ofast")
#pragma GCC target("avx2,tune=native")
using namespace std;

bool check(vector<int> &numbers)
{
	if(numbers.size() == 3)
		return numbers[2] < numbers[1] + numbers[0];
	else if(numbers.size() == 6)
	{
		bool dah = false;
		for(int cnt = 0; cnt <= 24; cnt++)
		{
			if(__builtin_popcount(cnt) != 2) continue;
			vector<int> t1,t2; t1.reserve(6); t2.reserve(6);
			for(int p = 0; p <= 4; p++)
			{
				if((1 << p) & cnt) t1.push_back(numbers[p]);
				else t2.push_back(numbers[p]);
			}
			t1.push_back(numbers[5]);
			dah = dah || (check(t1) && check(t2));
			if(dah) return dah;
		}
		return dah;	
	}
	return false;
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,Q; cin >> N >> Q;

	vector<int> v(N + 1);

	for(int i = 1; i <= N; i++)
		cin >> v[i];

	map<pair<int,int>,int> jah;
	for(int i = 1; i <= Q; i++)
	{
		int l,r; cin >> l >> r;

		// if(jah[{l,r}] != 0) cout << ((jah[{l,r}] == 1) ? "yes\n" : "no\n");

		if(r - l + 1 >= 48) cout << "yes\n";
		else if(jah[{l,r}] != 0)
		{
			cout << ((jah[{l,r}] == 1) ? "yes\n" : "no\n");
		}
		else
		{
			vector<int> aux; aux.reserve(r - l + 1);
			for(int j = l; j <= r; j++)
				aux.push_back(v[j]);

			sort(aux.begin(),aux.end());

			bool dah = false;
			int cnt = 0;
			for(int j = 0; j < aux.size() && !dah; j++)
			{
				vector<int> cur; cur.reserve(6);
				for(int k = 0; k <= 5 && j + k < aux.size(); k++)
					cur.push_back(aux[j + k]);
				if(cur.size() == 6) dah = dah || check(cur);

				while(cur.size() > 3) cur.pop_back();

				vector<int> cur2; cur2.reserve(3);
				for(int k = 3; k >=1 && j - k >= 0; k--)
				{
					cur2.push_back(aux[j - k]);
				}
				if(check(cur2)) cnt++;
				if(check(cur) && cnt) dah = true;
				if(dah) break;
			}
			jah[{l,r}] = (dah ? 1 : 2);
			if(dah) cout << "yes\n";
			else cout << "no\n";
		}
	}
}