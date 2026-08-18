#include<bits/stdc++.h>
using namespace std;
const int MAXN = 15;
vector<int> grafo[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    int cnt = 0;
    for(int i = 1; i <= n; i++) if(grafo[i].size() == 1) cnt++;

    int men = cnt - 1 + (n - cnt + 1);
    if(n - cnt % 2 == 1) men--;

    cout << men << " " << (((n - cnt)*(n - cnt - 1))/2);
}
