#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
ll a[N];
ll cnt[210];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    for(int i=1; i<=n; i++) cin>>a[i];

    ll ans = 0;
    for(int i=1; i<=n; i++){
        ans += cnt[a[i]%200];
        cnt[a[i]%200]++;
    }
    
    cout<<ans<<endl;

}