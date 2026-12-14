#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
const ll INF = 0x3f3f3f3f3f3f3f3f;
int c[N];
vector<int> g[N];
ll cnt[N];

ll dis[N], fa[N];
ll far = 0;
vector<int> used;

ll cnt1[N], cnt2[N];

void dfs(int u, int f, ll len){
    fa[u] = f;
    if(dis[u] > dis[far]) far = u;
    if(dis[u] == len){
        if(cnt[c[u]] == 0){
            used.push_back(u);
        }
        cnt[c[u]]++;
        return;
    }

    for(int v : g[u]){
        if(v == f) continue;

        dis[v] = dis[u]+1;
        dfs(v,u,len);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    for(int i=1; i<n; i++){
        int u,v; cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    for(int i=1; i<=n; i++) cin>>c[i];

    dfs(1,0,INF); int A = far;
    dis[A] = 0;

    dfs(A,0,INF); int B = far;
    ll D = dis[B];

    vector<int> path;
    for(int i=B; i; i=fa[i]){
        path.push_back(i);
    }

    if(path.size()%2 == 0){
        int center1 = path[path.size()/2-1];
        int center2 = path[path.size()/2];

        dis[center1] = 0; dfs(center1,center2,D/2);
        for(int x : used){
            cnt1[c[x]] = cnt[c[x]];
            cnt[c[x]] = 0;
        }

        used.clear();

        dis[center2] = 0; dfs(center2,center1,D/2);
        for(int x : used){
            cnt2[c[x]] = cnt[c[x]];
        }

        ll ans = 0;
        for(int x : used){
            ans += cnt1[c[x]]*cnt2[c[x]];
        }
        cout<<ans<<'\n';


    }else{
        int center = path[(path.size()+1)/2-1];

        ll ans = 0;
        for(int v : g[center]){
            used.clear();
            dis[v] = 1;
            dfs(v,center,D/2);
            
            for(int x : used){
                ans += cnt[c[x]]*cnt1[c[x]];
                cnt1[c[x]] += cnt[c[x]];
                cnt[c[x]] = 0;
            }
        }

        cout<<ans<<'\n';

    }



}