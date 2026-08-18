#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 5e3 + 10;
const int MAXA = 2e6 + 10;

int freq[MAXA*2];
int psum[MAXN][MAXN];
int arr[MAXN];

int32_t main()
{
    freopen("threesum.in", "r", stdin);
    freopen("threesum.out", "w", stdout);

    cin.tie(0)->sync_with_stdio(0);

    int n,q; cin >> n >> q;

    for(int i = 1; i <= n; i++)
        cin >> arr[i];

    for(int i = 1; i <= n; i++)
    {
        for(int j = i + 1; j <= n; j++)
        {
            // if(-(arr[i] + arr[j]) + MAXA)
            psum[i][j] += freq[-(arr[i] + arr[j]) + MAXA];
            freq[arr[j] + MAXA]++;
        }
        for(int j = i + 1; j <= n; j++)
            freq[arr[j] + MAXA]--;
    }

    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            psum[i][j] += psum[i-1][j] + psum[i][j-1] - psum[i-1][j-1];

    for(int i = 1; i <= q; i++)
    {
        int a,b; cin >> a >> b;

        cout << psum[b][b] - psum[a-1][b] - psum[b][a-1] + psum[a-1][a-1] << "\n";
    }

}
