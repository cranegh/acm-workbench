#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll d0[N], d1[N];
int C[N];

int n,m; 

struct edge{
    int v,c;
};
vector<edge> g[N];

struct state{
    int u,color;
    ll dis;
};

void bfs(){
    for(int i=1; i<=n; i++) d0[i] = INF;
    for(int i=1; i<=n; i++) d1[i] = INF;

    queue<state> q;
    d0[1] = 0;
    q.push({1,0,0ll});

    while(!q.empty()){
        auto [u,color,dis] = q.front();
        q.pop();

        for(auto [v,c] : g[u]){
            if(c == color) continue;

            if(d0[v] == INF){
                d0[v] = dis + 1;
                C[v] = c;

                q.push({v,c,d0[v]});
            }
            
            else if(d1[v] == INF && c != C[v]){
                d1[v] = dis + 1;

                q.push({v,c,d1[v]});
            }
        }
    }
}

int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    cin>>n>>m;
    for(int i=1; i<=m; i++){
        int u,v,c; cin>>u>>v>>c;
        g[u].push_back({v,c});
    }

    bfs();

    ll ans = d0[n];
    if(ans == INF) ans = -1;
    cout<<ans<<endl;
    
    return 0;
}