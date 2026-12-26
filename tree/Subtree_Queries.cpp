#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

vector<vector<int>> t;
vector<int> vals;
vector<int> preorder;
vector<int> preorder_vals;
vector<pair<int, int>> intervals;
void dfs(int u, int parent) {
    intervals[u].first = preorder.size();

    preorder.push_back(u);
    preorder_vals.push_back(vals[u]);
    for (int v : t[u]) {
        if (v == parent) continue;
        dfs(v, u);
    }

    intervals[u].second = preorder.size();
}
vector<ll> seg;
void build(int i, int l, int r) {
    if (l == r) {
        seg[i] = preorder_vals[l]; 
        return;
    }

    int m = l + (r - l) / 2;
    build(2 * i, l, m);
    build(2 * i + 1, m + 1, r);

    seg[i] = seg[2 * i] + seg[2 * i + 1];
}
void update(int i, int l, int r, int q, int x) {
    if (l == r) {
        seg[i] = x;
        return;
    }

    int m = l + (r - l) / 2;
    if (q <= m) {
        update(2 * i, l, m, q, x);
    } else {
        update(2 * i + 1, m + 1, r, q, x);
    }

    seg[i] = seg[2 * i] + seg[2 * i + 1];
}
ll query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return seg[i];
    }
    if (r < ql || l > qr) {
        return 0;
    }

    int m = l + (r - l) / 2;
    ll left = query(2 * i, l, m, ql, qr);
    ll right = query(2 * i + 1, m + 1, r, ql, qr);

    return left + right;
}


int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    t = vector<vector<int>>(n);
    vals = vector<int>(n);
    for (int& v : vals) {
        cin >> v;
    }
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;

        t[a - 1].push_back(b - 1);
        t[b - 1].push_back(a - 1);
    }

    intervals = vector<pair<int, int>>(n);
    dfs(0, 0);

    seg = vector<ll>(4 * n);
    build(1, 0, n - 1);

    for (int i = 0; i < q; i++) {
        int type, u;
        cin >> type >> u;
        u--;

        auto [l, r] = intervals[u];
        r--;
        if (type == 1) {
            int x;
            cin >> x;
            
            update(1, 0, n - 1, l, x);
        } else {
            cout << query(1, 0, n - 1, l, r) << '\n';
        }
    }

    return 0;
}