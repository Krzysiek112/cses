#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> t;
vector<int> dp;
int dfs(int u, int parent) {
    int max_d1 = 0;
    int max_d2 = 0;
    int res = 0;
    for (int v : t[u]) {
        if (v == parent) continue;

        res = max(res, dfs(v, u));
        if (dp[v] + 1 > max_d1) {
            swap(max_d1, max_d2);
            max_d1 = dp[v] + 1;
        } else if (dp[v] + 1 > max_d2) {
            max_d2 = dp[v] + 1;
        }
    }

    dp[u] = max_d1;
    return max(res, max_d1 + max_d2);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    t = vector<vector<int>>(n);
    dp = vector<int>(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;

        t[a - 1].push_back(b - 1);
        t[b - 1].push_back(a - 1);
    }

    cout << dfs(0, -1) << '\n';
    return 0;
}