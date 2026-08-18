#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXT = 1e5 + 10;
const int MAXN = 2e3 + 10;
int a[MAXT], b[MAXT];

int c[MAXN], d[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int S, T, M ,N; cin >> S >> T >> M >> N;

    for(int i = 1; i <= T; i++)
        cin >> a[i];

    for(int i = 1; i <= T; i++)
        cin >> b[i];

        // cerr << "penis \n";
    for(int i = 1; i <= M; i++)
        cin >> c[i];

    for(int i = 1; i <= N; i++)
        cin >> d[i];

    bool colision = false;

    for(int i = 1; i <= M; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            int meeting;

            meeting = (S + (d[j] - c[i]));

            if(meeting%2 == 0)
            {
                meeting /= 2;

                if(meeting > b[T]) continue;

                int id = lower_bound(b + 1, b + (T + 1),meeting) - (b);

                // cerr << meeting << " " << a[id] << " " << b[id] << "||\n";
                if(a[id] < meeting && b[id] > meeting)
                    colision = true;
            }
            else
            {
                meeting /= 2;

                if(meeting > b[T]) continue;

                int id = lower_bound(b + 1, b + (T + 1),meeting) - (b);

                if(a[id] <= meeting && b[id] > meeting)
                    colision = true;
            }
        }
    }

    if(colision) cout << "YES\n";
    else cout << "NO\n";
}
