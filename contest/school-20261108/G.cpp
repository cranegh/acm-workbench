#include<bits/stdc++.h>

using namespace std;
using ll = long long;

void solve(){
    ll n,x; cin>>n>>x;

    ll ans = 0;
    for(ll i=0; (1ll<<i)<=x; i++){
        if((1ll<<i)&x) ans += i+1; 
    }
    if(ans <= n) cout<<"YES\n";
    else cout<<"NO\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}
