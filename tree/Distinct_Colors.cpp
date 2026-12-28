#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> t;
vector<int> colors;
vector<int> res;
unordered_set<int> dfs(int u, int parent) {
    unordered_set<int> big;
    big.insert(colors[u]);

    for (int v : t[u]) {
        if (v == parent) continue;

        unordered_set<int> small = dfs(v, u);
        if (small.size() > big.size()) swap(small, big);
        
        for (int c : small) {
            big.insert(c);
        }
    }

    res[u] = big.size();
    return big;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    colors = vector<int>(n);
    for (int& c : colors) {
        cin >> c;
    }
    t = vector<vector<int>>(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;

        t[a - 1].push_back(b - 1);
        t[b - 1].push_back(a - 1);
    }

    res = vector<int>(n);
    dfs(0, 0);

    for (int r : res) {
        cout << r << " ";
    }

    return 0;
}