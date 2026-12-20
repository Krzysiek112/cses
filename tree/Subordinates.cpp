#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> t;
vector<int> dp;
void dfs(int u, int parent) {
    int s = 0;
    for (int v : t[u]) {
        if (v == parent) continue;

        dfs(v, u);
        s += dp[v] + 1;
    }

    dp[u] = s;
}

int main() {
    int n;
    cin >> n;

    t = vector<vector<int>>(n + 1);
    dp = vector<int>(n + 1);
    for (int u = 2; u <= n; u++) {
        int v;
        cin >> v;

        t[v].push_back(u);
    }

    dfs(1, 1);
    for (int i = 1; i <= n; i++) {
        cout << dp[i] << " ";
    }

    return 0;
}