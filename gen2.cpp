#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    mt19937 rng(stoi(argv[1]));

    for (int i=0;i<3;i++) {
        int a = rng()%5 + 1;
        int b = rng()%5 + 1;
        cout<<a<<' '<<b<<endl;
    }

    return 0;
}