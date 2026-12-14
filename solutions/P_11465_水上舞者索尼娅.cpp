#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const ll MOD = 1e9+7;

ll qpow(ll a, ll n){
    ll res = 1;
    while(n > 0){
        if(n%2 == 1) res = (res * a)%MOD;
        a = (a*a)%MOD;
        n/=2;
    }
    return res%MOD;
}

ll inv(int x){
    return qpow(x,MOD-2);
}

void solve()
{
    int n,k; cin>>n>>k;

    ll ans = qpow(k+1,n) - 1;
    ans = ans * (k+1) %MOD;
    ans = ans * inv(k)%MOD;

    cout<<ans<<'\n';

}

int main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}

