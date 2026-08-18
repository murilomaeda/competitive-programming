#include<bits/stdc++.h>
#define int long long
using namespace std;
const int BONGA = 3e7 + 10;
const int MAXN = 1e5 + 10;

int perm[MAXN];
int32_t main()
{
    srand(time(0));
    cin.tie(0)->sync_with_stdio(0);
    int n,k; cin >> n >> k;

    int cur = 0;
    for(int i = 1; i <= n; i++)
    {
        cin >> perm[i];
        cur += abs(i - perm[i]);
    }

    bool dah = false;
    for(int id = 1; id <= BONGA; id++)
    {
        int i = (rand()%n) + 1;
        int j = (rand()%n) + 1;
        while(i == j) j = (rand()%n) + 1;
        int dif = -abs(i - perm[i]) - abs(j - perm[j]) + abs(i - perm[j]) + abs(j - perm[i]);
        if(cur + dif == k) dah = true;
    }
    if(cur - k == 0) dah = true;
    if(dah) cout << "S";
    else cout << "N";
}
