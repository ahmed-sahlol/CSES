#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
struct Node {
    int val;
    int sum;
 
    Node() : val(0), sum(0) {}
 
    void upd(int x, int y) {
        val = x;
        sum = y;
    }
};
 
struct segment_tree {
    int tree_szie;
    vector<Node> segdata;
 
    segment_tree(int n) {
        tree_szie = 1;
        while (tree_szie < n) tree_szie *= 2;
        segdata.assign(2 * tree_szie, {});
    }
 
 
    Node merge(Node lf, Node ri) {
        Node ans = Node();
        ans.sum = lf.sum + ri.sum;
        return ans;
    }
 
    void set(int idx, int val, int y, int ni, int lx, int rx) {
        if (rx - lx == 1) {
            segdata[ni].upd(val, y);
            return;
        }
        int mid = (lx + rx) / 2;
        if (idx >= mid) set(idx, val, y, 2 * ni + 2, mid, rx);
        else set(idx, val, y, 2 * ni + 1, lx, mid);
        segdata[ni] = merge(segdata[2 * ni + 1], segdata[2 * ni + 2]);
    }
 
    void set(int idx, int val, int y) {
        set(idx, val, y, 0, 0, tree_szie);
    }
 
    pair<int, int> query(int k, int ni, int lx, int rx) {
        if (rx - lx == 1) return {segdata[ni].val, lx};
        int mid = (lx + rx) / 2;
        if (segdata[2 * ni + 1].sum >= k) return query(k, 2 * ni + 1, lx, mid);
        else return query(k - segdata[2 * ni + 1].sum, 2 * ni + 2, mid, rx);
    }
 
    pair<int, int> query(int k) { return query(k, 0, 0, tree_szie); }
};
 
void work() {
    int n;
    cin >> n;
    vector<int> v(n);
    for (auto &i: v)cin >> i;
    segment_tree seg(n);
    for (int i = 0; i < n; ++i) seg.set(i, v[i], 1);
    for (int i = 1, a; i <= n; ++i) {
        cin >> a;
        auto ans = seg.query(a);
        cout << ans.first << ' ';
        seg.set(ans.second, ans.first, 0);
    }
}
 
int32_t main() {
#ifndef ONLINE_JUDGE
    freopen("D:\\Work\\input.txt", "r", stdin);
    freopen("D:\\Work\\output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tc = 1;
//    cin >> tc;
    while (tc--) {
        work();
    }
}
