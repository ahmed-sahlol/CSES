#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
struct Node {
    int val;
 
    Node() {
        val = 0;
    }
 
    void change(int x) {
        val = x;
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
 
    Node query(int l, int r, int ni, int lx, int rx) {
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
};
 
struct coordinateCopmression {
private:
    vector<int> init;
 
    void compress(vector<int> &v) {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    }
 
public:
    int sz;
 
    coordinateCopmression(vector<int> &v) {
        init = v;
        compress(init);
        sz = init.size();
    }
 
    int index(int val) {
        return lower_bound(init.begin(), init.end(), val) - init.begin();
    }
 
    int initVal(int idx) {
        return init[idx];
    }
};
 
void work() {
    int n, q;
    cin >> n >> q;
    vector<int> v(n);
    for (auto &i: v)cin >> i;
    vector<int> nums = v;
    vector<pair<char, array<int, 2>>> query;
    for (int i = 0; i < q; ++i) {
        char c;
        int l, r;
        cin >> c >> l >> r;
        query.push_back({c, {l, r}});
        nums.push_back(l), nums.push_back(r);
        nums.push_back(l + 1), nums.push_back(r + 1);
    }
    coordinateCopmression co(nums);
    for (auto &i: v) i = co.index(i);
    sagara seg(co.sz + 12);
    for (int i = 0; i < n; ++i) seg.set(v[i], seg.query(v[i], v[i] + 1).val + 1);
    for (auto [c, _]: query) {
        auto [l, r] = _;
        if (c == '?') {
            cout << seg.query(co.index(l), co.index(r) + 1).val << el;
            continue;
        }
        --l;
        int me = seg.query(v[l], v[l] + 1).val;
        seg.set(v[l], me - 1);
        v[l] = co.index(r);
        seg.set(v[l], seg.query(v[l], v[l] + 1).val + 1);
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
