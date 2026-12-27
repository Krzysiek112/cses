#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> t;
vector<int> vals;
vector<int> sizes;
vector<int> depth;
vector<int> parents;
int dfs1(int u, int parent, int d) {
    parents[u] = parent;
    depth[u] = d;
    int children = 1;
    for (int v : t[u]) {
        if (v == parent) continue;
        children += dfs1(v, u, d + 1);
    }

    sizes[u] = children;
    return children;
}
vector<int> hld;
vector<int> pos; // pos[u] = idx in hld array of u
vector<int> up; // up[u] = last parent in the heavy chain of u
void find_hld(int u, int parent, int top_heavy) {
    pos[u] = hld.size();
    up[u] = top_heavy;
    hld.push_back(vals[u]);

    int pref_max = 0;
    int heavy = -1;
    for (int v : t[u]) {
        if (v == parent) continue;

        if (pref_max < sizes[v]) {
            heavy = v;
            pref_max = sizes[v];
        }
    }

    if (heavy == -1) return;
    find_hld(heavy, u, top_heavy);
    for (int v : t[u]) {
        if (v == parent || v == heavy) continue;

        find_hld(v, u, v);
    }
}

int seg_size;
vector<int> seg;
void build(int n) {
    seg_size = 1;
    while (seg_size < n) seg_size *= 2;

    seg = vector<int>(2 * seg_size, INT_MIN);
    for (int i = 0; i < n; i++) {
        seg[i + seg_size] = hld[i];
    }

    for (int i = seg_size - 1; i > 0; i--) {
        seg[i] = max(seg[2 * i], seg[2 * i + 1]);
    }
}
void update(int s, int x) {
    int i = s + seg_size;
    seg[i] = x;
    i /= 2;
    while (i > 0) {
        seg[i] = max(seg[2 * i], seg[2 * i + 1]);
        i /= 2;
    }
}
int query(int ql, int qr) {
    int res = INT_MIN;
    ql += seg_size;
    qr += seg_size;
    while (ql <= qr) {
        if (ql % 2 == 1) {
            res = max(res, seg[ql]);
            ql++;
        }
        if (qr % 2 == 0) {
            res = max(res, seg[qr]);
            qr--;
        }
        ql /= 2;
        qr /= 2;
    }
    return res;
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

    sizes = vector<int>(n);
    depth = vector<int>(n);
    parents = vector<int>(n);
    dfs1(0, -1, 0);

    pos = vector<int>(n);
    up = vector<int>(n);
    hld.reserve(n);
    find_hld(0, 0, 0);

    build(n);

    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            int s, x;
            cin >> s >> x;

            s--;
            update(pos[s], x);
        } else {
            int a, b;
            cin >> a >> b;

            a--;
            b--;

            int ans = INT_MIN;
            while (up[a] != up[b]) {
                if (depth[up[a]] < depth[up[b]]) {
                    swap(a, b);
                }

                ans = max(ans, query(pos[up[a]], pos[a]));
                a = parents[up[a]];
            }

            if (pos[a] > pos[b]) {
                swap(a, b);
            }
            ans = max(ans, query(pos[a], pos[b]));
            cout << ans << " ";
        }
    }

    return 0;
}