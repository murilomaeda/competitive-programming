#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
vector<int> primes;
int marc[MAXN];

void setup()
{
    for(int i = 2; i < MAXN; i++)
    {
        if(!marc[i])
        {
            primes.push_back(i);

            for(int j = i; j < MAXN; j += i)
                marc[j] = 1;
        }
    }
    // cerr << primes.size() << "||\n";
}

bool comp(pair<int,int> a, pair<int,int> b)
{
    if(a.first == b.first) return a.second < b.second;
    return a.first > b.first;
}

void solve()
{
    int N; cin >> N;

    vector<pair<int,int>> div;

    int aux = N;
    for(int cur : primes)
    {
        if(aux == 1 || aux < cur) break;
        int qtd = 0;
        while((aux%cur) == 0)
        {
            aux /= cur;
            qtd++;
        }
        if(qtd > 0)
            div.push_back({qtd,cur});
    }

    if(aux != 1) div.push_back({1,aux});
    sort(div.begin(),div.end(),comp);



    cout << div[0].first << "\n";

    int cnt = div[0].first - 1;
    vector<int> resp;
    while(cnt--)
    {
        resp.push_back(div[0].second);
        N /= div[0].second;
    }
    resp.push_back(N);

    for(int cur : resp)
        cout << cur << " ";
    cout << "\n";

}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    setup();

    while(T--)
        solve();
}
