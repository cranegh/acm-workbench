#include<bits/stdc++.h>

using namespace std;
using ll = long long;

void solve(){
    ll n,x; cin>>n>>x;

    ll rem = x;
    ll d = 1;
    ll cur = 1;
    while(rem > 0 && d<=n){
        if(2*cur <= rem) cur*=2;
        else{
            rem -= cur;
            cur = 1;
        }
        d++;
    }

    if(rem == 0) cout<<"YES\n";
    else cout<<"NO\n";

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}
