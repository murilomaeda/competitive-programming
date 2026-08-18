#include <bits/stdc++.h>

using namespace std;

const int MAXN = 1e5 + 10;
const int MOD = 99998357;

struct pair_hash {
	size_t operator()(const pair<int, int> ponto) const {
		return (ponto.first*MAXN)%MOD + ponto.second;
	}
};

const int SQRT = 316;

int main() {
	int n;
	cin >> n;

	unordered_set<pair<int, int>, pair_hash> points;
	vector<vector<int>> columns(MAXN);
	for (int i = 0; i < n; ++i) {
		int x, y;
		cin >> x >> y;

		points.emplace(x, y);
		columns[x].push_back(y);
	}

	int ans = 0;
	for (int x = 0; x < MAXN; ++x)
		if (columns[x].size() < SQRT) {
			sort(columns[x].begin(), columns[x].end());

			for (int i = 0; i < columns[x].size(); ++i)
				for (int j = i + 1; j < columns[x].size(); ++j)  {
					int y1 = columns[x][i], y2 = columns[x][j];
					int d = y2 - y1;

					if (points.count(make_pair(x - d, y1)) && points.count(make_pair(x - d, y2)))
						++ans;
				}
		}
		else {
			for (auto [x1, y1]: points) if (x1 < y1 && points.count(make_pair(x, y1))) {
				int d = x - x1;
				if (points.count(make_pair(x1, y1 + d)) && points.count(make_pair(x, y1 + d)))
					++ans;
			}
		}

	cout << ans << "\n";
}
