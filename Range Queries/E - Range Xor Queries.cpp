#include <bits/stdc++.h>
 
#define int long long
 
#define el '\n'
 
using namespace std;
 
void work() {
    int n, q;
    cin >> n >> q;
    vector<int> v(n + 1), pre(n + 5, 0);
    for (int i = 1; i <= n; i++) {
        cin >> v[i];
        pre[i] = pre[i - 1] ^ v[i];
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << (pre[r] ^ pre[l - 1]) << el;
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
////////////////////////////////////////////////////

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
 
const int N=2e5+5;
 
int n,q,v[N],T[N][22],Log[N];
 
int merge(int a,int b) {
    return (a^b);
}
 
void build() {
    for (int i = 0; i < n; i++) {
        T[i][0] = v[i];
    }
    for (int pw = 1; (1 << pw) <= n; pw++) {
        for (int i = 0; i + (1 << pw) <= n; i++) {
            T[i][pw] = merge(T[i][pw - 1], T[i + (1 << (pw - 1))][pw - 1]);
        }
    }
}
 
int query2(int l,int r) {
    int sz = r - l + 1;
    int pw = Log[sz];
    return merge(T[l][pw], T[r - (1 << pw) + 1][pw]);
}
 
int query(int l,int r) {
    if (r < l) {
        return 0;
    }
    int sz = r - l + 1;
    int ret = 0;
    for (int i = 0; i < 22; i++) {
        if ((sz >> i) & 1) {
            return merge(query(l + (1 << i), r), T[l][i]);
        }
    }
    return ret;
}
 
void preCount() {
    Log[1] = 0;
    for (int i = 2; i < N; i++) {
        Log[i] = Log[i >> 1] + 1;
    }
}
 
signed main()
{
    __();
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    preCount();
    cin>>n>>q;
    for(int i=0;i<n;i++) cin>>v[i];
    build();
    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, r--;
        cout << query(l, r) << el;
    }
    return 0;
}

////////////////////////////////////////////////////////////////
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
        sum = 0;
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
        ans.sum = (lf.sum^ri.sum);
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
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << seg.get(--l, r).sum << el;
    }
    return 0;
}
