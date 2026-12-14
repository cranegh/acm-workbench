#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
const ll INF = 0x3f3f3f3f3f3f3f3f;
ll a[N], S[N], premx[N], sufmx[N], premn[N], sufmn[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n; cin>>n;
    for(int i=1; i<=n; i++) cin>>a[i];

    for(int i=1; i<=n; i++) S[i] = S[i-1] + a[i];
    sufmn[n+1] = INF, sufmx[n+1] = -INF;
    for(int i=1; i<=n; i++) premx[i] = max(premx[i-1],S[i]);
    for(int i=1; i<=n; i++) premn[i] = min(premn[i-1],S[i]);
    for(int i=n; i>=1; i--) sufmx[i] = max(sufmx[i+1],S[i]);
    for(int i=n; i>=1; i--) sufmn[i] = min(sufmn[i+1],S[i]);

    // for(int i=1; i<=n; i++){
    //     cerr<<premx[i]<<'\n';
    //     cerr<<premn[i]<<'\n';
    //     cerr<<sufmx[i]<<'\n';
    //     cerr<<sufmn[i]<<'\n';
    // }

    ll ans = S[n]+1;
    for(int i=1; i<=n; i++){
        ll mx = max(premx[i-1], sufmx[i] - 2*a[i]);
        ll mn = min(premn[i-1], sufmn[i] - 2*a[i]);;

        ans = max(ans, mx-mn+1);
    }

    cout<<ans<<endl;

    return 0;
}