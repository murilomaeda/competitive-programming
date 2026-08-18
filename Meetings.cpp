#include<bits/stdc++.h>
using namespace std;
const int MAXN = 5e4 + 10;


struct cow
{
    int weight,pos,dir,t;

    cow(int weight = 0, int pos = 0, int dir = 0, int t = 0) : weight(weight), pos(pos), dir(dir), t(t) {}

    bool operator<(cow outro)
    {
        return pos < outro.pos;
    }
};


cow cows[MAXN];
int psum[MAXN], final[MAXN];
vector<int> lft,rgt;
int N,L;
int total = 0;
bool calc(int T)
{
    int cur = 0;
    for(int i = 1; i <= N; i++)
    {
        if(cows[i].t <= T)
        {
            cur += final[i];
        }
    }

    if(cur >= (total + 1)/2) return true;
    return false;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    freopen("meetings.in", "r", stdin);
    freopen("meetings.out", "w", stdout);

    cin >> N >> L;
    int mxt = 0;
    for(int i = 1; i <= N; i++)
    {
        int a,b,c,d; cin >> a >> b >> c;
        total += a;
        if(c == 1)
            d = L - b;
        else
            d = b;

        mxt = max(mxt,d);
        cows[i] = cow(a,b,c,d);
    }

    sort(cows + 1,cows + (1 + N));

    for(int i = 1; i <= N; i++)
    {
        psum[i] = psum[i-1] + (cows[i].dir == -1);
        if(cows[i].dir == -1)
            lft.push_back(i);
        else
            rgt.push_back(i);
    }

    for(int i = 1; i <= N; i++)
    {
        // cerr << cows[i].weight << " " << cows[i].t << "||\n";
        if(cows[i].dir == 1)
        {
            int inFront = psum[N] - psum[i - 1];
            final[i] = cows[i + inFront].weight;
        }
        else
        {
            int inFront = (i - 1) - psum[i - 1];
            final[i] = cows[i - inFront].weight;
        }
    }

    int ini = 0, fim = mxt + 1;

    while(ini < fim)
    {
        int m = (ini + fim - 1)/2;

        if(calc(m)) fim = m;
        else ini = m + 1;
    }


    int resp = 0;
    int first = 0;
    int last = 0;

    // cerr << fim << "||\n";
    for(int cur : rgt)
    {
        cow at = cows[cur];

        while(first < lft.size() && cows[lft[first]].pos < at.pos)
            first++;

        last = first;
        while(last < lft.size() && (cows[lft[last]].pos - at.pos + 1)/2 <= fim)
        {
            last++;
        }

        // cerr << cows[lft[first]].weight << " " << cows[lft[last - 1]].weight << "||\n";

        resp += last - first;
    }

    cout << resp << "\n";
}
