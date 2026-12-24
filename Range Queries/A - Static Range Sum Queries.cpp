#include <bits/stdc++.h>
#define int long long
#define el '\n'
using namespace std;
void __()
{
#ifndef ONLINE_JUDGE
    freopen("C:\\Users\\AIA\\test\\Input.txt", "r", stdin);
    freopen("C:\\Users\\AIA\\test\\Output.txt", "w", stdout);
#endif
}
signed main()
{
    __();
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n,q;cin>>n>>q;
    vector<int>v(n),pre(n);
    for(int i=0;i<n;i++)
    {
        cin>>v[i];
        pre[i]=v[i];
        if(i) pre[i]+=pre[i-1];
    }
    while(q--)
    {
        int l,r;cin>>l>>r;l--,r--;
        cout<<pre[r]-(l?pre[l-1]:0)<<el;
    }
    return 0;
}
