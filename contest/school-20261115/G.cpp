#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const ll MOD = 1000000007;
map<int,int>mp;
void fac(ll n){
    for(ll i=2; n/i>=i; i++){
        if(n%i==0){
            ll cnt = 0;
            while(n%i==0){
                cnt++;
                n/=i;
            }
            mp[i]+=cnt;
        }
    }
    if(n>1) mp[n]++;
}


void solve(){
    int n; cin>>n;
    mp.clear();
    for(int i=2;i<=n;i++){
        fac(i);
    }
    ll ans=1;
    for(auto [x,y]:mp){
        ans=(ans*(y+1))%MOD;
    }
    cout<<ans<<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int id,T; cin>>id>>T;
    while(T--) solve();

    return 0;

}