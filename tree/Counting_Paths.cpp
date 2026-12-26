#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> t;
vector<vector<int>> up;
vector<int> diff;
vector<int> depth;
vector<int> res;
void assign_parent(int u, int parent, int d) {
    up[u][0] = parent;
    depth[u] = d;
    for (int v : t[u]) {
        if (v == parent) continue;
        assign_parent(v, u, d + 1);
    }
}
int dfs(int u, int parent) {
    int sweep = diff[u];
    for (int v : t[u]) {
        if (v == parent) continue;
        sweep += dfs(v, u);
    }
    res[u] = sweep;
    return sweep;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    t = vector<vector<int>>(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;

        t[a - 1].push_back(b - 1);
        t[b - 1].push_back(a - 1);
    }

    const int log = log2(n) + 1;
    up = vector<vector<int>>(n, vector<int>(log + 1));
    depth = vector<int>(n);
    assign_parent(0, -1, 0);
    for (int k = 1; k <= log; k++) {
        for (int u = 0; u < n; u++) {
            if (up[u][k - 1] == -1) {
                up[u][k] = -1;
            } else {
                up[u][k] = up[up[u][k - 1]][k - 1];
            }
        }
    }

    diff = vector<int>(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        a--;
        b--;

        diff[a]++;
        diff[b]++;
        if (depth[a] < depth[b]) {
            swap(a, b);
        }

        int diff_d = depth[a] - depth[b];
        for (int j = 0; (1 << j) <= diff_d; j++) {
            if (diff_d & (1 << j)) {
                a = up[a][j];
            }
        }

        if (a == b) {
            diff[a]--;
            if (up[a][0] != -1) {
                diff[up[a][0]]--;
            }
            continue;
        }

        for (int j = log; j >= 0; j--) {
            if (up[a][j] != up[b][j]) {
                a = up[a][j];
                b = up[b][j];
            }
        }

        if (up[a][1] != -1) {
            diff[up[a][1]]--;
        }
        if (up[a][0] != -1) {
            diff[up[a][0]]--;
        }
    }

    res = vector<int>(n);
    dfs(0, -1);

    for (int r : res) {
        cout << r << " ";
    }

    return 0;
}