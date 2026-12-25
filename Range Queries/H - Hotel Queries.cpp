#include "bits/stdc++.h"
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
void __() {
#ifndef ONLINE_JUDGE
    freopen("D:\\TEST\\Output.txt", "w", stdout);
    freopen("D:\\TEST\\Input.txt", "r", stdin);
#endif
}
 
/*  Don't forget from the river to the sea palestine will be free  */
 
struct Node {
    int sum,idx;
 
    Node() {
        sum = 0;
        idx=-1;
    }
 
    Node(int x) {
        sum = x;
    }
 
    void change(int x) {
        sum = x; // update
    }
};
 
struct SegTree {
    long long tree_size;
    vector<Node> SegData;
 
    SegTree(long long n) {
        tree_size = 1;
        while (tree_size < n) tree_size *= 2;
        SegData.assign(2 * tree_size, Node());
    }
 
    Node merge(Node &lf, Node &ri) {
        Node ans = Node();
        ans.sum = max(lf.sum, ri.sum);
        ans.idx = (ans.sum == lf.sum ? lf.idx : ri.idx);
        return ans;
    }
 
    void set(long long idx, long long val, long long ni, long long lx, long long rx) {
        if (rx - lx == 1) {
            SegData[ni].change(val);
            return;
        }
        long long mid = (rx + lx) >> 1;
        if (idx < mid) set(idx, val, 2 * ni + 1, lx, mid);
        else set(idx, val, 2 * ni + 2, mid, rx);
 
        SegData[ni] = merge(SegData[2 * ni + 1], SegData[2 * ni + 2]);
    }
 
    void set(long long idx, long long val) // 0 - base
    {
        set(idx, val, 0, 0, tree_size);
    }
 
    Node query(int lf,int ri,int ni,int need) {
        if (ri - lf == 1) return SegData[ni];
        if (SegData[ni * 2 + 1].sum >= need) return query(lf, (lf + ri) / 2, ni * 2 + 1, need);
        return query((lf + ri) / 2, ri, ni * 2 + 2, need);
    }
 
    void init(vector<pair<int,int>> &arr, long long ni, long long lx, long long rx) {
        if (rx - lx == 1) {
            if (lx < arr.size())SegData[ni].sum =arr[lx].first,SegData[ni].idx=arr[lx].second;
            return;
        }
        long long mid = (rx + lx) >> 1;
        init(arr, 2 * ni + 1, lx, mid);
        init(arr, 2 * ni + 2, mid, rx);
        SegData[ni] = merge(SegData[2 * ni + 1], SegData[2 * ni + 2]);
    }
 
    void init(vector<pair<int,int>> &arr) {
        init(arr, 0, 0, tree_size);
    }
};
 
signed main() {
    __();
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n,q;cin>>n>>q;
    vector<pair<int,int>>arr;
    for(int i=0;i<n;++i){
        int a;cin>>a;
        arr.push_back({a,i});
    }
    SegTree seg=SegTree(n);
    seg.init(arr);
    while (q--) {
        int room;
        cin >> room;
        if (seg.SegData[0].sum < room) {
            cout << 0 << ' ';
            continue;
        }
        Node now = seg.query(0, seg.tree_size, 0, room);
        cout << 1 + now.idx << ' ';
        seg.set(now.idx, now.sum - room);
    }
    return 0;
}
