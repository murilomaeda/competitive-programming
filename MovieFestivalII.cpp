#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 2e5 + 10;

pair<int,int> movies[MAXN];
multiset<int> fins;

bool cmp(pair<int,int> a, pair<int,int> b)
{
    if(a.ss == b.ss) return a.ff < b.ff;
    return a.ss < b.ss;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,k; cin >> n >> k;

    for(int i = 0; i < n; i++)
    {
        int a,b; cin >> a >> b;
        movies[i] = {a,b};
    }

    sort(movies, movies + n, cmp);

    int cnt = 0;

    for(int i = 0; i < k; i++) fins.insert(0);

    for(int i = 0; i < n; i++)
    {

        auto cur = movies[i];
        // cerr << cur.ff << " " << cur.ss << "||\n";

        if(*fins.begin() <= cur.ff)
        {
            cnt++;
            fins.erase(--fins.upper_bound(cur.ff));
            fins.insert(cur.ss);
        }
    }

    cout << cnt;
}
