#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
const ll INF = 0x3f3f3f3f3f3f3f3f;

void solve(){
    int n,k; cin>>n>>k;
    vector<int> a(n+1,0);
    vector<int> pre(n+1,0);
    for(int i=1; i<=n; i++) cin>>a[i];

    for(int i=1; i<=n; i++){
        pre[i] = pre[i-1] + (a[i-1] != a[i]);
    }

    int ans = 0;
    for(int i=1; i<=k; i++){
        int l = i, r = n-k+i;
        int res = pre[r] - pre[l];

        if(res == 0) ans++;
    }

    cout<<ans<<'\n';
}

int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}