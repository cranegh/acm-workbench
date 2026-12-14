#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 100005;
struct edge{
    int v;
    ll w;
};

int n;
vector<edge> g[N];
int color[N];

void dfs(int u, int f){
    for(auto[v,w] : g[u]){
        if(v == f) continue;
        
        if(w%2 == 0) color[v] = color[u];
        else color[v] = 1 - color[u];

        dfs(v,u);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1; i<n; i++){
        int u,v; ll w;
        cin>>u>>v>>w;

        g[u].push_back({v,w});
        g[v].push_back({u,w});
    }

    color[1] = 0;
    dfs(1,0);

    for(int i=1; i<=n; i++) cout<<color[i]<<'\n';


    return 0;
}