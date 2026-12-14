#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 300005;
const ll INF = 0x3f3f3f3f3f3f3f3f;
int c[N];
int l[N], r[N];

int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    int n; cin>>n;
    for(int i=1; i<=n; i++) cin>>c[i];
    l[1] = INF, r[n] = INF;

    for(int i=2; i<=n; i++){
        if(c[i] == c[i-1]) l[i] = l[i-1] + 1;
        else l[i] = 1;
    }
    
    for(int i=n-1; i>=1; i--){
        if(c[i] == c[i+1]) r[i] = r[i+1] + 1;
        else r[i] = 1;
    }

    for(int i=1; i<=n; i++){
        cout<<min(l[i],r[i])<<" ";
    }

    return 0;
}