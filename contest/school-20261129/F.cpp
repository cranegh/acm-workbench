#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
ll p[N], tr[N];
int n; 

int lowbit(int x){
    return x & -x;
}

void update(int x){
    for(int i=x; i<=n; i+=lowbit(i)) tr[i]++;
}

ll getsum(int x){
    ll res = 0;
    for(int i=x; i>0; i-=lowbit(i)) res += tr[i];
    return res;
}

void solve(){
    cin>>n;
    for(int i=1; i<=n; i++) cin>>p[i];
    for(int i=1; i<=n; i++) tr[i] = 0;

    ll ans = 0;
    for(int i=1; i<=n; i++){
        ans += getsum(n) - getsum(p[i]);
        update(p[i]);
    }

    cout<<ans<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}