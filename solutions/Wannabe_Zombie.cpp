#include<bits/stdc++.h>

using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    vector<ll> x(n);
    for(int i=0; i<n; i++) cin>>x[i];

    for(int i=0; i<n; i++){
        ll cur = 0;
        if(i == 0 || i == n-1){
            cur = (x[n-1] - x[0])/2;
        }else{
            ll lf = (x[i] - x[i-1])/2;
            ll lx = (x[i] + x[i-1])/2;
            lf += max((x[n-1]-lf-lx)/2,(lx-x[0]-lf)/2);

            ll rt = (x[i+1] - x[i])/2;
            ll rx = (x[i] + x[i+1])/2;
            rt += max((x[n-1]-rt-rx)/2,(rx-x[0]-rt)/2);

            cur = min(lf,rt);
        }

        cout<<cur<<'\n';
    }
    
    return 0;
}