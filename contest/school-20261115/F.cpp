#include<bits/stdc++.h>

using namespace std;
using ll = long long;

struct op{
    ll b,c;
    bool operator < (const op& u)
    {
        return c > u.c;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n,m; cin>>n>>m;
    vector<int> a(n);
    for(int i=0; i<n; i++) cin>>a[i];

    vector<op> v(m);
    for(int i=0; i<m; i++){
        cin>>v[i].b>>v[i].c;
    }

    sort(a.begin(),a.end());
    sort(v.begin(),v.end());

    int curi = 0, curb = 0;

    for(int i=0; i<n; i++){
        if(a[i] < v[curi].c){
            a[i] = v[curi].c;
            curb++;
            if(curb == v[curi].b){
                curb = 0;
                curi++;
            }
        }else{
            break;
        }
        if(curi >= m) break;
    }

    ll sum = 0;
    for(int i=0; i<n; i++) sum += a[i];

    cout<<sum;

    return 0;

}