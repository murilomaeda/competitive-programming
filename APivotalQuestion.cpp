#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6 + 10;

int v[MAXN], marc[MAXN];
int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N; cin >> N;

	int aux = -MAXN;

	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		if(v[i] >= aux) marc[i]++;
		aux = max(v[i],aux);
	}
	aux = MAXN;
	vector<int> resp;
	for(int i = N; i >= 1; i--)
	{
		if(v[i] <= aux) marc[i]++;
		aux = min(v[i],aux);
		if(marc[i] == 2) resp.push_back(v[i]);
	}

	reverse(resp.begin(),resp.end());
	cout << resp.size() << " ";
	for(int i = 0; i < min((int) resp.size(),100); i++)
	{
		cout << resp[i] << " ";
	}
}