#include<bits/stdc++.h>

using namespace std;
using ll = long long;

void solve(){
    ll n,x,y; cin>>n>>x>>y;
    string s; cin>>s;
    vector<ll> c(n+1);
    for(int i=1; i<=n; i++) cin>>c[i];
    vector<ll> pre(n+1,0);
    vector<ll> suf(n+2,0);

    s = " " + s;
    for(int i=1; i<=n; i++){
        if(s[i] == '1' || s[i] == '2'){
            pre[i] = pre[i-1] + 1;
        }else{
            pre[i] = 0;
        }
    }
    
    for(int i=n; i>=1; i--){
        if(s[i] == '1' || s[i] == '2'){
            suf[i] = suf[i+1] + 1;
        }else{
            suf[i] = 0;
        }
    }

    ll sum = 0;
    for(int i=1; i<=n; i++){
        if(s[i] == '2'){
            sum += x;
            sum += pre[i];
        }
        else if(s[i] == '1'){
            sum += y;
            sum += pre[i];
        }
    }

    ll mx = 0;
    for(int i=1; i<=n; i++){
        ll curdelta = 0;

        if(s[i] == '1'){
            curdelta += x-y;
        }else if(s[i] == '0'){
            curdelta += x;
            curdelta += (suf[i+1]+1)*(pre[i-1]+1);
        }
        curdelta += c[i];

        if(curdelta > mx) mx = curdelta;
    }

    ll ans = sum + mx;
    cout<<ans<<'\n';
    

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}
