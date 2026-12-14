#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 305;
const ll INF = 0x3f3f3f3f3f3f3f3f;
int a[N];
int fa[N];
int p[N][N];
int ans[N];

vector<int> v[N];

int root(int x){
    if(fa[x] == x) return x;
    return fa[x] = root(fa[x]);
}

void merge(int x, int y){
    if(root(x) != root(y)) fa[root(x)] = root(y);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    for(int i=1; i<=n; i++) cin>>a[i];

    for(int i=1; i<=n; i++){
        string s; cin>>s;
        for(int j=1; j<=n; j++){
            p[i][j] = s[j-1] - '0';
        }
    }

    for(int i=1; i<=n; i++) fa[i] = i;

    for(int i=1; i<=n; i++){
        for(int j=1; j<=i; j++){
            if(p[i][j] == 1) merge(i,j);
        }
    }

    for(int i=1; i<=n; i++){
        v[root(i)].push_back(i); 
    }

    for(int i=1; i<=n; i++){
        if(!v[i].empty()){
            vector<int> curp;
            vector<int> curv;
            for(int& x : v[i]) curp.push_back(x);
            for(int& x : v[i]) curv.push_back(a[x]);

            sort(curp.begin(),curp.end());
            sort(curv.begin(),curv.end());
            for(int j=0; j<v[i].size(); j++) ans[curp[j]] = curv[j];
        }
    }

    for(int i=1; i<=n; i++) cout<<ans[i]<<" ";

    return 0;

}