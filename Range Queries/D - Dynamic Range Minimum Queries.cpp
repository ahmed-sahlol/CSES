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
    int sum;
 
    Node() {
        sum = 1e15;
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
        ans.sum = min(lf.sum,ri.sum);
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
 
    Node get(long long l, long long r, long long ni, long long lx, long long rx) {
        if (lx >= l && rx <= r) return SegData[ni];
        if (lx >= r || rx <= l) return Node();
        long long mid = (rx + lx) >> 1;
        Node lf = get(l, r, 2 * ni + 1, lx, mid);
        Node ri = get(l, r, 2 * ni + 2, mid, rx);
 
        return merge(lf, ri);
    }
 
    Node get(long long l, long long r) {
        return get(l, r, 0, 0, tree_size);
    }
 
    void init(vector<long long> &arr, long long ni, long long lx, long long rx) {
        if (rx - lx == 1) {
            if (lx < arr.size())SegData[ni] = Node(arr[lx]);
            return;
        }
        long long mid = (rx + lx) >> 1;
        init(arr, 2 * ni + 1, lx, mid);
        init(arr, 2 * ni + 2, mid, rx);
        SegData[ni] = merge(SegData[2 * ni + 1], SegData[2 * ni + 2]);
    }
 
    void init(vector<long long> &arr) {
        init(arr, 0, 0, tree_size);
    }
};
 
signed main()
{
    __();
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n,q;cin>>n>>q;
    vector<int>arr(n);for(auto &i:arr)cin>>i;
    SegTree seg=SegTree(n);
    seg.init(arr);
    while (q--){
        int op;cin>>op;
        if(op==1){
            int idx,val;cin>>idx>>val;idx--;
            seg.set(idx,val);
        } else{
            int l,r;cin>>l>>r;
            cout<<seg.get(--l,r).sum<<el;
        }
    }
    return 0;
}
