#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 100005;
ll a[N];

void solve(){
    int n; cin>>n;
    ll l,r; cin>>l>>r;

    bool pp = true;
    for(int i=1; i<=n; i++){
        if(l%i == 0) a[i] = l;
        else if(l-(l%i)+i <= r) a[i] = l-(l%i)+i;
        else{
            pp = false;
        }
    }

    if(!pp) cout<<"NO\n";
    else{
        cout<<"YES\n";
        for(int i=1; i<=n; i++) cout<<a[i]<<" ";
        cout<<'\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}