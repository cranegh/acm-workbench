#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 300005;
ll a[N];
map<ll,ll> cnt;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    for(int i=1; i<=n; i++) cin>>a[i];

    ll ans = 0;
    for(int i=1; i<=n; i++){
        ans += i-1;
        ans -= cnt[a[i]];
        cnt[a[i]]++;
    }
    
    cout<<ans<<endl;

}