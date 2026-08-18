#include<bits/stdc++.h>
#define int long long
using namespace std;


int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int N,M,K; cin >> N >> M >> K;

    vector<int> v(N);

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i - 1];
    }

    sort(v.begin(),v.end(),greater<int>());

    vector<int> app(M);
    for(int i = 1; i <= M; i++)
    {
        cin >> app[i - 1];
    }

    sort(app.begin(),app.end(),greater<int>());

    int id = 0;
    
    int resp = 0;
    for(int i = 0; i < M; i++)
    {

        while(id < N and v[id] > app[i] + K) id++;
        if(id == N) break;
        if(app[i] - K <=  v[id] && v[id] <= app[i] + K) {resp++; id++;}
    }  

    cout << resp << "\n";
}
