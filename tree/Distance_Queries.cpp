#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> t;
vector<vector<int>> parent;
vector<int> depth;
void assign_parents(int u, int par, int d) {
    parent[u][0] = par;
    depth[u] = d;
    for (int v : t[u]) {
        if (v == par) continue;
        assign_parents(v, u, d + 1);
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    t = vector<vector<int>>(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;

        t[a - 1].push_back(b - 1);
        t[b - 1].push_back(a - 1);
    }

    const int log = 19;
    parent = vector<vector<int>>(n, vector<int>(log + 1));
    depth = vector<int>(n);
    assign_parents(0, 0, 0);
    for (int p = 1; p <= log; p++) {
        for (int u = 0; u < n; u++) {
            parent[u][p] = parent[parent[u][p - 1]][p - 1];
        }
    }

    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        
        a--;
        b--;
        if (depth[a] < depth[b]) {
            swap(a, b);
        }

        int depth1 = depth[a];
        int depth2 = depth[b];
        int depth_diff = depth[a] - depth[b];
        for (int l = 0; (1 << l) <= depth_diff; l++) {
            if ((1 << l) & depth_diff) {
                a = parent[a][l];
            }
        }

        if (a == b) {
            cout << depth_diff << '\n';
            continue;
        }

        for (int l = log; l >= 0; l--) {
            if (parent[a][l] != parent[b][l]) {
                a = parent[a][l];
                b = parent[b][l];
            }
        }

        int lca_depth = depth[parent[a][0]];
        cout << (depth1 - lca_depth) + (depth2 - lca_depth) << '\n';
    }

    return 0;
}