#include<bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
	mt19937 rng(stoi(argv[1]));
    int N = rng()%27 + 3;
    cout << N << "\n";
    vector<int> v; 
    for(int i = 0; i < N; i++) v.push_back(i);
    random_shuffle(v.begin(),v.end());
	for(int x : v) cout << x << " ";
	cout << "\n";
}