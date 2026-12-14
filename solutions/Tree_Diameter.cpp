#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;
vector<int> g[N];

int n;
ll far = 0;
int pos = 0;

void dfs(int u, int f, ll d){
    if(d > far){
        far = d;
        pos = u;
    }

    for(int v : g[u]){
        if(v == f) continue;

        dfs(v,u,d+1);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1; i<n; i++){
        int u,v; cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs(1,0,0);
    int A = pos; far = 0;
    dfs(A,0,0);
    cout<<far<<endl;

    return 0;
}