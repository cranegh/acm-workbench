#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const ll MOD = 100000000-3; 
const int N = 200005;

ll a[N], cnt[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    for(int i=1; i<=n; i++) cin>>a[i];

    ll ans = 1;
    for(int i=1; i<=n; i++){
        if(i > 1 && a[i] == a[i-1]){
            cnt[a[i]]++;
            continue;
        }

        ans += i-1;
        ans -= cnt[a[i]];

        cnt[a[i]]++;
    }

    cout<<ans<<endl;

    return 0;
}