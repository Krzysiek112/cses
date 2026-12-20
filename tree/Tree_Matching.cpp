#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> t;
vector<vector<int>> dp;
/* 
dp[u][0]: max score with node u unmatched
dp[u][1]: max score with node u matched
*/
void dfs(int u, int parent) {
    int dp0 = 0;
    for (int v : t[u]) {
        if (v == parent) continue;

        dfs(v, u);

        dp0 += dp[v][1];
    }

    dp[u][0] = dp0;
    for (int v : t[u]) {
        if (v == parent) continue;

        dp[u][1] = max(dp[u][1], dp0 - dp[v][1] + dp[v][0] + 1);
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    t = vector<vector<int>>(n);
    dp = vector<vector<int>>(n, vector<int>(2));
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        t[u - 1].push_back(v - 1);
        t[v - 1].push_back(u - 1);
    }

    dfs(0, 0);
    cout << max(dp[0][0], dp[0][1]) << '\n';


    return 0;
}