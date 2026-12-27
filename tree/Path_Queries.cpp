#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

vector<int> vals;
vector<vector<int>> t;
vector<int> preorder;
vector<ll> preorder_vals;
vector<pair<int, int>> intervals;
void dfs(int u, int parent, ll sum) {
    sum += vals[u];

    intervals[u].first = preorder.size();
    preorder.push_back(u);
    preorder_vals.push_back(sum);
    for (int v : t[u]) {
        if (v == parent) continue;
        dfs(v, u, sum);
    }
    intervals[u].second = preorder.size();
}
vector<ll> seg;
vector<ll> lazy;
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
void push(int i, int l, int r) {
    seg[i] += (r - l + 1) * lazy[i];
    if (l != r) {
        lazy[2 * i] += lazy[i];
        lazy[2 * i + 1] += lazy[i];
    }
    lazy[i] = 0;
}
void update(int i, int l, int r, int ql, int qr, ll x) {
    if (r < ql || l > qr) {
        return;
    }
    if (ql <= l && r <= qr) {
        lazy[i] += x;
        push(i, l, r);
        return;
    }

    push(i, l, r);

    int m = l + (r - l) / 2;
    update(2 * i, l, m, ql, qr, x);
    update(2 * i + 1, m + 1, r, ql, qr, x);

    seg[i] = seg[2 * i] + seg[2 * i + 1];
}
ll query(int i, int l, int r, int q) {
    push(i, l, r);
    if (l == r) {
        return seg[i];
    }

    int m = l + (r - l) / 2;
    if (q <= m) {
        return query(2 * i, l, m, q);
    } else {
        return query(2 * i + 1, m + 1, r, q);
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    vals = vector<int>(n);
    for (int& v : vals) {
        cin >> v;
    }
    t = vector<vector<int>>(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;

        t[a - 1].push_back(b - 1);
        t[b - 1].push_back(a - 1);
    }

    intervals = vector<pair<int, int>>(n);
    dfs(0, -1, 0);

    seg = vector<ll>(4 * n);
    lazy = vector<ll>(4 * n);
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

            int diff = x - vals[u];
            vals[u] = x;
            update(1, 0, n - 1, l, r, diff);
        } else {
            cout << query(1, 0, n - 1, l) << '\n';
        }
    }

    return 0;
}