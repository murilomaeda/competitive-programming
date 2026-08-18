#include<bits/stdc++.h>
using namespace std;
struct Evento
{
    // -1 = Pico
    // 1 = Vale
    int tp,h;

    Evento(int a, int b) : tp(a), h(b) { }
};

bool cmp(Evento a, Evento b)
{
    if(a.h == b.h) return a.tp < b.tp;
    return a.h < b.h;
}

void solve()
{
    int n,d; cin >> n >> d;

    vector<int> heights;
    vector<Evento> v;

    heights.push_back(0);
    for(int i = 0; i < n; i++)
    {
        // cerr << heights.size() << "bonga\n";
        int aux; cin >> aux;
        if(heights.back() == aux) continue;
        heights.push_back(aux);
    }
    heights.push_back(0);

    for(int i = 1; i < heights.size() - 1; i++)
    {
        if(heights[i - 1] < heights[i] && heights[i] > heights[i + 1]) v.emplace_back(-1,heights[i]);
        if(heights[i - 1] > heights[i] && heights[i] < heights[i + 1]) v.emplace_back(1,heights[i]);
        // cerr << v.size() << "uhul\n";
        // cerr << heights[i - 1] << " " << heights[i] << " " << heights[i + 1] << "B\n";

    }

    sort(v.begin(),v.end(),cmp);

    int regions = 1;
    int id = 0;
    for(int i = 0; i < d; i++)
    {
        int curH; cin >> curH;
        // cerr << v.size();
        while(id < v.size() && v[id].h <= curH)
        {
            // cerr << v[id].h << "|| ";
            regions += v[id].tp;
            id++;
        }
        cout << regions << " ";
    }
    cout << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;
    while(t--) solve();
}
