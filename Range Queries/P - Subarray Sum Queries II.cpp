#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
struct Node {
    int sum, mx, pre, suff;
 
    Node() { sum = pre = suff = mx = 0; }
 
    Node(int x) { sum = pre = suff = mx = x; }
 
    void change(int x) { sum = pre = suff = mx = x; }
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
        ans.mx = max({lf.suff + ri.pre, lf.mx, ri.mx});
        ans.pre = max(lf.pre, lf.sum + ri.pre);
        ans.suff = max({ri.sum + lf.suff, ri.suff});
        ans.sum = lf.sum + ri.sum;
        return ans;
    }
 
    Node query(int l, int r, int ni, int lx, int rx) {
        if (l >= rx || lx >= r) return Node();
        if (lx >= l && r >= rx) return segdata[ni];
        int mid = (lx + rx) / 2;
        Node lf = query(l, r, 2 * ni + 1, lx, mid);
        Node ri = query(l, r, 2 * ni + 2, mid, rx);
        return merge(lf, ri);
    }
 
    Node query(int l, int r) { return query(l, r, 0, 0, tree_size); }
 
    void set(int idx, int val, int ni, int lx, int rx) {
        if (rx - lx == 1) {
            segdata[ni].change(val);
            return;
        }
        int mid = (lx + rx) / 2;
        if (idx >= mid) set(idx, val, 2 * ni + 2, mid, rx);
        else set(idx, val, 2 * ni + 1, lx, mid);
        segdata[ni] = merge(segdata[2 * ni + 1], segdata[2 * ni + 2]);
    }
 
    void set(int idx, int val) { set(idx, val, 0, 0, tree_size); }
 
    void init(vector<int> &arr, int ni, int lx, int rx) {
        if (rx - lx == 1) {
            if (lx < arr.size())segdata[ni] = Node(arr[lx]);
            return;
        }
        int mid = (rx + lx) >> 1;
        init(arr, 2 * ni + 1, lx, mid);
        init(arr, 2 * ni + 2, mid, rx);
        segdata[ni] = merge(segdata[2 * ni + 1], segdata[2 * ni + 2]);
    }
 
    void init(vector<int> &arr) { init(arr, 0, 0, tree_size); }
};
 
void work() {
    int n, q;
    cin >> n >> q;
    vector<int> v(n);
    for (auto &i: v)cin >> i;
    sagara seg(n);
    seg.init(v);
    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, --r;
        cout << max(0LL, seg.query(l, r + 1).mx) << el;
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
