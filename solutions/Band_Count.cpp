#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 300005;
ll dr[N],dc[N];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll h,w,n,q;
    cin>>h>>w>>n>>q;

    vector<ll> r(n);
    vector<ll> c(n);
        
    for(int i=0; i<n; i++){
        cin>>r[i]>>c[i];
    }

    vector<ll> xr = r;
    vector<ll> xc = c;

    sort(xr.begin(),xr.end());
    sort(xc.begin(),xc.end());

    xr.erase(unique(xr.begin(),xr.end()),xr.end());
    xc.erase(unique(xc.begin(),xc.end()),xc.end());

    for(int i=0; i<n; i++){
        int rr = lower_bound(xr.begin(),xr.end(),r[i]) - xr.begin() + 1;
        dr[rr]++;

        int cc = lower_bound(xc.begin(),xc.end(),c[i]) - xc.begin() + 1;
        dc[cc]++;
    }

    for(int i=1; i<=xr.size(); i++) dr[i] += dr[i-1];
    for(int i=1; i<=xc.size(); i++) dc[i] += dc[i-1];

    for(int i=0; i<q; i++){
        int op; cin>>op;
        if(op == 1){
            ll u,d; cin>>u>>d;
            int uu = lower_bound(xr.begin(),xr.end(),u) - xr.begin() + 1;
            int dd = lower_bound(xr.begin(),xr.end(),d) - xr.begin() + 1;

            if(xr[dd-1] != d) dd--;
            ll cur = dr[dd] - dr[uu-1];
            cout<<cur<<'\n';
        }else if(op == 2){
            ll l,r; cin>>l>>r;
            int lll = lower_bound(xc.begin(),xc.end(),l) - xc.begin() + 1;
            int rr = lower_bound(xc.begin(),xc.end(),r) - xc.begin() + 1;
            
            if(xc[rr-1] != r) rr--;
            ll cur = dc[rr] - dc[lll-1];
            cout<<cur<<'\n';
        }
    }

    return 0;
}
