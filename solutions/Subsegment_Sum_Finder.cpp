#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 300005;
ll pre[N];
vector<ll> p;

int getidx(ll x){
    return lower_bound(p.begin(),p.end(),x) - p.begin() + 1;
}

struct Fenwick{
    int n;
    vector<ll> tr;

    Fenwick(int n) : n(n), tr(n+1,0){}

    int lowbit(int x){
        return x & -x;
    }

    void add(int x, ll k){
        for(; x<=n; x += lowbit(x)){
            tr[x] += k;
        }
    }

    ll query(int x){
        ll res = 0;
        for(; x > 0; x -= lowbit(x)){
            res += tr[x];
        }
        return res;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n,l,r;
    cin>>n>>l>>r;
    
    vector<ll> a(n);
    for(auto &x:a) cin>>x;

    for(int i=1; i<=n; i++){
        pre[i] = a[i-1] + pre[i-1];
    }

    p.push_back(pre[0]);
    for(int i=1; i<=n; i++){
        p.push_back(pre[i]);
    }

    sort(p.begin(),p.end());
    p.erase(unique(p.begin(),p.end()),p.end());

    Fenwick fw(p.size());
    int pos = getidx(pre[0]);
    fw.add(pos,1);

    ll ans = 0;

    for(int i=1; i<=n; i++){
        ll L = pre[i] - r;
        ll R = pre[i] - l;

        int p1 = upper_bound(p.begin(),p.end(),R) - p.begin();
        int p2 = lower_bound(p.begin(),p.end(),L) - p.begin();

        ll res = fw.query(p1) - fw.query(p2);
        ans += res;

        fw.add(getidx(pre[i]),1);
    }

    cout<<ans<<endl;

    return 0;
}