#include<bits/stdc++.h>

using namespace std;
using ll = long long;

vector<int> pos;
vector<ll> ANS;
ll ans = 0;

void dfs(int x, ll ans){
    if(x == pos.size()){
        ANS.push_back(ans);
        return;
    }

    dfs(x+1,ans);
    dfs(x+1,ans|1ll<<pos[x]);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n; cin>>n;

    for(ll i=0; (1ll<<i)<=n; i++){
        if((1ll<<i)&n) pos.push_back(i); 
    }

    dfs(0,0);
    sort(ANS.begin(),ANS.end());
    for(ll x : ANS) cout<<x<<'\n';

    return 0;
}