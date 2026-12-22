#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

vector<vector<int>> t;
vector<ll> edge_weight;
vector<ll> res;
ll dfs1(int u, int parent) {
    ll sum_of_dists = 0;
    for (int v : t[u]) {
        if (v == parent) continue;

        sum_of_dists += dfs1(v, u);
        sum_of_dists += edge_weight[v];
        edge_weight[u] += edge_weight[v];
    }
    return sum_of_dists;
}
void dfs2(int u, int parent, ll cnt_edges_up, ll cur_res) {
    ll edge_weight_up = parent == -1 ? 0 : edge_weight[u];
    res[u] = cur_res - edge_weight_up + cnt_edges_up;
    for (int v : t[u]) {
        if (v == parent) continue;
        cnt_edges_up += edge_weight[v];
    }

    for (int v : t[u]) {
        if (v == parent) continue;
        dfs2(v, u, cnt_edges_up - edge_weight[v] + 1, res[u]);
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    t = vector<vector<int>>(n);
    edge_weight = vector<ll>(n, 1);
    res = vector<ll>(n);
    edge_weight[0]--;
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;

        t[a - 1].push_back(b - 1);
        t[b - 1].push_back(a - 1);
    }

    ll root_res = dfs1(0, 0);
    dfs2(0, -1, 0, root_res);

    for (int i = 0; i < n; i++) {
        cout << res[i] << " ";
    }

    return 0;
}