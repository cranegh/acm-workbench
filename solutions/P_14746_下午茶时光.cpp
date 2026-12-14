#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 300005;
const ll INF = 0x3f3f3f3f3f3f3f3f;
ll a[N];
ll dp[3] = {0, -INF, -INF};

int main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    ll n,C; cin>>n>>C;
    
    for(int i=1; i<=n; i++) cin>>a[i];

    for(int i=1; i<=n; i++){
        ll ndp0 = 0; for(int i=0; i<3; i++) ndp0 = max(ndp0,dp[i]);

        ll ndp1 = 0;
        ndp1 = max(dp[0] - C, dp[2]) + a[i];

        ll ndp2 = dp[1];

        dp[0] = ndp0;
        dp[1] = ndp1;
        dp[2] = ndp2;
    }

    ll ans = 0;
    for(int i=0; i<3; i++) ans = max(dp[i],ans);

    cout<<ans<<endl;

    return 0;
}

