#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
struct Node {
    int val;
    int add_lazy, set_lazy;
    bool has_set;
 
    Node() {
        val = 0;
        add_lazy = 0;
        set_lazy = 0;
        has_set = false;
    }
 
    Node(int x) {
        val = x;
        add_lazy = 0;
        set_lazy = 0;
        has_set = false;
    }
 
    void apply_set(int x, int lx, int rx) {
        val = x * (rx - lx);
        set_lazy = x;
        add_lazy = 0;
        has_set = true;
    }
 
    void apply_add(int x, int lx, int rx) {
        val += x * (rx - lx);
        if (has_set)
            set_lazy += x;
        else
            add_lazy += x;
    }
};
 
struct sagara {
    vector<Node> segdata;
    int tree_size;
 
    sagara(int n) {
        tree_size = 1;
        while (tree_size < n) tree_size *= 2;
        segdata.assign(2 * tree_size, Node());
    }
 
    Node merge(Node &lf, Node &ri) {
        Node ans = Node();
        ans.val = lf.val + ri.val;
        return ans;
    }
 
    void propagate(int ni, int lx, int rx) {
        if (rx - lx == 1) return;
 
        int mid = (lx + rx) / 2;
 
        if (segdata[ni].has_set) {
            segdata[2 * ni + 1].apply_set(segdata[ni].set_lazy, lx, mid);
            segdata[2 * ni + 2].apply_set(segdata[ni].set_lazy, mid, rx);
            segdata[ni].has_set = false;
        }
 
        if (segdata[ni].add_lazy != 0) {
            segdata[2 * ni + 1].apply_add(segdata[ni].add_lazy, lx, mid);
            segdata[2 * ni + 2].apply_add(segdata[ni].add_lazy, mid, rx);
            segdata[ni].add_lazy = 0;
        }
    }
 
    Node query(int l, int r, int ni, int lx, int rx) {
        propagate(ni, lx, rx);
        if (l >= rx || lx >= r) return Node();
        if (lx >= l && r >= rx) return segdata[ni];
        int mid = (lx + rx) / 2;
        Node lf = query(l, r, 2 * ni + 1, lx, mid);
        Node ri = query(l, r, 2 * ni + 2, mid, rx);
        return merge(lf, ri);
    }
 
    Node query(int l, int r) {
        return query(l, r, 0, 0, tree_size);
    }
 
    void update(int l, int r, int val, int d, int ni, int lx, int rx) {
        propagate(ni, lx, rx);
 
        if (l >= rx || lx >= r) return;
 
        if (lx >= l && rx <= r) {
            if (d == 1)
                segdata[ni].apply_add(val, lx, rx);
            else
                segdata[ni].apply_set(val, lx, rx);
            return;
        }
 
        int mid = (lx + rx) / 2;
 
        update(l, r, val, d, 2 * ni + 1, lx, mid);
        update(l, r, val, d, 2 * ni + 2, mid, rx);
 
        segdata[ni] = merge(segdata[2 * ni + 1], segdata[2 * ni + 2]);
    }
 
    void update(int l, int r, int val, int d) { update(l, r, val, d, 0, 0, tree_size); }
 
    void init(vector<long long> &arr, long long ni, long long lx, long long rx) {
        if (rx - lx == 1) {
            if (lx < arr.size())segdata[ni] = Node(arr[lx]);
            return;
        }
        long long mid = (rx + lx) >> 1;
        init(arr, 2 * ni + 1, lx, mid);
        init(arr, 2 * ni + 2, mid, rx);
        segdata[ni] = merge(segdata[2 * ni + 1], segdata[2 * ni + 2]);
    }
 
    void init(vector<long long> &arr) { init(arr, 0, 0, tree_size); }
};
 
void work() {
    int n, q;
    cin >> n >> q;
    vector<int> v(n);
    for (auto &i: v)cin >> i;
    sagara seg(n);
    seg.init(v);
    int type, l, r, x;
    while (q--) {
        cin >> type >> l >> r;
        if (type <= 2) {
            cin >> x;
            seg.update(l - 1, r, x, type);
            continue;
        }
        cout << seg.query(l - 1, r).val << el;
    }
}
 
int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int tc = 1;
//    cin >> tc;
    for (int T = 1; T <= tc; ++T) {
//        cout << "Case " << T << ": ";
        work();
    }
}
