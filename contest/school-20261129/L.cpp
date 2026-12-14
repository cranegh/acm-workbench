#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const double g = 9.8;

void solve(){
    ll vx,vy,k,b; cin>>vx>>vy>>k>>b;

    double x0 = 1.0*(vx*vy - k*vx*vx)/g;
    double y0 = x0*vy/vx - 1.0/2*g*x0*x0/(vx*vx);

    if(y0 < 0){
        if(x0 < 0){
            x0 = 0;
        }else{
            x0 = 2.0*vx*vy/g;
        }
        y0 = 0;
    }


    double d = 1.0*abs(k*x0 - y0 + b)/sqrt(k*k+1);


    cout<<fixed<<setprecision(12);
    cout<<d<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}