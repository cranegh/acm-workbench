#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
int n, m;
vector<int> g[N];
int color[N];
ll cnt[2];
bool bipartite = 1;

void dfs(int u){
    for(int v : g[u]){
        if(color[v] == color[u]){
            bipartite = false;
            return;
        }

        if(color[v] == 1 - color[u]) continue;

        color[v] = 1 - color[u];
        cnt[color[v]]++;
        dfs(v);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;
    for(int i=1; i<=n; i++) color[i] = -1;
    
    for(int i=0; i<m; i++){
        int u,v; cin>>u>>v;
        
        g[u].push_back(v);
        g[v].push_back(u);
    }

    ll ans = 1ll*n*(n-1)/2 - m;

    for(int i=1; i<=n; i++){
        if(color[i] != -1) continue;
        color[i] = 0;
        cnt[0] = 1;
        cnt[1] = 0;

        dfs(i);

        ans -= cnt[0]*(cnt[0]-1)/2;
        ans -= cnt[1]*(cnt[1]-1)/2;

    }

    if(!bipartite) ans = 0;

    cout<<ans<<'\n';

    return 0;
}