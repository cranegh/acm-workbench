#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 200005;

vector<int> nxt[N];

struct can{
    int id;
    int vt;

    bool operator < (const can& u)
    {
        if(vt == u.vt) return id < u.id;
        else return vt > u.vt; 
    }
};


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n,m; cin>>n>>m;
    vector<can> v(n);

    for(int i=0; i<n; i++) v[i].id = i;

    for(int i=0; i<m; i++){
        int a,b; cin>>a>>b;
        a--, b--;

        v[a].vt++;
        nxt[a].push_back(b);
    }

    vector<can> vv = v;
    sort(vv.begin(),vv.end());

    for(int i=0; i<n; i++){
        auto cur = vv[0];
        if(vv[0].id == i) cur = vv[1];

        vector<can> res;
        res.push_back(cur);

        map<int,int> mp;
        for(int x : nxt[i]){
            if(mp.count(x)==0){
                mp[x] = v[x].vt+1;
            }else{
                mp[x]++;
            }
        }

        for(auto [id , vt] : mp){
            res.push_back({id,vt});
        }

        sort(res.begin(),res.end());

        cout<<res[0].id+1<<'\n';

    }

    


    return 0;
}