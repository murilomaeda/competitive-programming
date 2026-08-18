#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;

struct obstacle
{
    int x,a,b;

    obstacle(int x = 0, int a = 0, int b = 0) : x(x), a(a), b(b) {}


};

const int MAXN =5e5 + 10;

obstacle v[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,X; cin >> N >> X;

    for(int i = 1; i <= N; i++)
    {
        int x,a,b; cin >> x >> a >> b;

        v[i] = obstacle(x,a,b);
    }
    v[0] = obstacle(0,-INF,INF);
    v[N + 1] = obstacle(X,-INF,INF);

    int cnt = 0;
    int curX = 0;
    int curY = 0;
    bool dah = true;
    for(int i = 1; i <= N; i++)
    {
        if(v[i].a + 1 - curY > v[i].x - curX)
            dah = false;


        int sobe = (v[i].x - curX + v[i].a + 1 - curY + 1)/2;
        cnt += sobe;
        curY += sobe - (v[i].x - curX - sobe);
        curX = v[i].x;

        if(curY <= v[i].a || curY >= v[i].b)
            dah = false;
    }

    if(!dah)
    {
        cout << "NIE\n";
        return 0;
    }
    else
        cout << cnt << "\n";
}
