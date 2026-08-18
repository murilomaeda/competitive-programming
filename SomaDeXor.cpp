#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;


int v[MAXN],p[MAXN],marc[33][2];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        p[i] = v[i]^p[i-1];
        // cerr << p[i] << "||\n";
    }
    // cerr << "\n";

    int resp = 0;
    for(int i = 0; i <= N; i++)
    {
        for(int j = 0; j <= 31; j++)
        {
            if(p[i]&(1LL << j))
            {
                resp += (1LL << j)*marc[j][0];

                // cerr << i << " " << j << " " << (1LL << j)*marc[j][0] << "||\n";
            }
            else
            {
                resp += (1LL << j)*marc[j][1];
                // cerr << (1LL << j)*(marc[j][1]) << " <-- \n";
            }
        }

        for(int j = 0; j <= 31; j++)
        {
            if((p[i]&(1LL << j)) == 0)
            {
                marc[j][0]++;
            }
            else
                marc[j][1]++;
        }
    }

    cout << resp << "\n";
}
