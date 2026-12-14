#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 100005;
const ll MOD = 998244353;
ll B[N], R[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,x,y; cin>>n>>x>>y;

    R[n] = 1;
    for(int i=n; i>=2; i--){
        ll TB = (B[i] + x*R[i])%MOD; 

        R[i-1] = (R[i] + TB)%MOD;
        B[i-1] = y*TB%MOD;
    }

    cout<<B[1]%MOD;

    return 0;
}