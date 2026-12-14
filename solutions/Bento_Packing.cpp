#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 25;
const ll INF = 0x3f3f3f3f3f3f3f3f;
ll a[N], b[N];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n,w; cin>>n>>w;
    for(int i=0; i<n; i++) cin>>a[i]>>b[i];

    ll ans = 0;
    for(int mask=0; mask<(1<<n); mask++){
        ll resa = 0;
        ll resb = 0;

        for(int i=0; i<n; i++){
            if(mask&(1<<i)){
                resa += a[i];
                resb += b[i];
            }
        }

        if(resb > w) continue;
        if(resa > ans) ans = resa;
    }

    cout<<ans<<endl;

    return 0;
}

