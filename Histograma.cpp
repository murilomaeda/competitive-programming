#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve(int N)
{
    if(!N) return;
    vector<int> v(N + 2);

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
    }

    vector<int> esq(N + 1), dir(N + 1);

    //Guardo o ÍNDICE das colunas
    v[0] = -1;
    stack<int> candidatas; candidatas.push(0);

    for(int i = 1; i <= N; i++)
    {
        while(v[candidatas.top()] >= v[i]) 
            candidatas.pop();

        esq[i] = candidatas.top();
        candidatas.push(i);
    }

    while(!candidatas.empty()) candidatas.pop();
    v[N + 1] = -1;
    candidatas.push(N + 1);
    for(int i = N; i >= 1; i--)
    {
        while(v[candidatas.top()] >= v[i])
            candidatas.pop();

        dir[i] = candidatas.top();
        candidatas.push(i);
    }

    int resp = 0;
    for(int i = 1; i <= N; i++)
    {
        resp = max(resp,v[i]*((dir[i] - 1) - (esq[i] + 1) + 1));
    }

    cout << resp << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N;
    while(cin >> N)
        solve(N);

}   