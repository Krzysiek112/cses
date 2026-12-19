#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> g;
vector<int> res;
vector<vector<pair<int, int>>> dp;
void top_2_max(int x, int y, int val) {
    if (dp[x][0].second < val) {
        swap(dp[x][1], dp[x][0]);
        dp[x][0] = {y, val};
    } else if (dp[x][1].second < val) {
        dp[x][1] = {y, val};
    }
}

int dfs1(int u, int parent) {
    for (int v : g[u]) {
        if (v == parent) continue;

        int d = dfs1(v, u) + 1;
        top_2_max(u, v, d);
    }

    return dp[u][0].second;
}
void dfs2(int u, int parent, int dp_up) {
    res[u] = max(dp[u][0].second, dp_up);
    for (int v : g[u]) {
        if (v == parent) continue;

        if (dp[u][0].first == v) {
            dfs2(v, u, max(dp_up, dp[u][1].second) + 1);
        } else {
            dfs2(v, u, max(dp_up, dp[u][0].second) + 1);
        }
    }
}

int main() {
    int n;
    cin >> n;

    g = vector<vector<int>>(n);
    for (int _ = 0; _ < n - 1; _++) {
        int u, v;
        cin >> u >> v;

        g[u - 1].push_back(v - 1);
        g[v - 1].push_back(u - 1);
    }

    res = vector<int>(n);
    dp = vector<vector<pair<int, int>>>(n, vector<pair<int, int>>(2));
    dfs1(0, -1);
    dfs2(0, -1, 0);

    for (const int& d : res) {
        cout << d << " ";
    }

    return 0;
}