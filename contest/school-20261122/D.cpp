#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
const ll INF = 0x3f3f3f3f3f3f3f3f;
ll a[N], k[N];

struct num{
    ll val;
    int pos;

    bool operator < (const num& u) const
    {
        if(val == u.val) return pos > u.pos;
        else return val < u.val;
    }
};

void solve(){
    priority_queue<num> pq;

    int n; cin>>n;

    cin>>a[0];
    for(int i=1; i<=n; i++) cin>>a[i]>>k[i];

    for(int i=1; i<=n; i++){
        pq.push({a[i-1],i-1});

        while(pq.top().pos < k[i]) pq.pop();

        cout<<pq.top().pos<<'\n';
    }

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;

}