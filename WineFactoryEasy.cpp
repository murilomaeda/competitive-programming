#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e5 + 10;

int v[MAXN];

struct node
{
    
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,Q; cin >> N >> Q;

    vector<int> a(N + 1),b(N + 1);

    for(int i = 1; i <= N; i++)
        cin >> a[i];
    for(int i = 1; i <= N; i++)
        cin >> b[i];

    for(int i = 1; i <= N; i++)
    {
        v[i] = v[i-1] + a[i] - b[i];
    }
}
