#include<iostream>
#include<algorithm>

using namespace std;
using ll = long long;

const ll MOD =  20100403;
const int N = 2000005;

ll fac[N];

ll qpow(ll a, ll b){
    ll res = 1;
    while(b > 0){
        if(b & 1) res = res * a %MOD;
        a = a * a %MOD;
        b >>= 1;
    }
    return res;
}

void init(int n){
    fac[0] = 1;

    for(int i=1; i<=n; i++){
        fac[i] = fac[i-1] * i %MOD;
    }
}

ll inv(ll x){
    return qpow(x,MOD-2);
}

ll C(ll b, ll a){
    return fac[a] * inv(fac[b]) %MOD * inv(fac[a-b]) %MOD;
}

int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    ll n,m; cin>>n>>m;
    ll tot = n+m;
    init(tot);

    ll ans = (C(n,tot) + MOD - C(m-1,tot))%MOD;

    cout<<ans<<endl;
    
    return 0;
}