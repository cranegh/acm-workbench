#include<bits/stdc++.h>

using namespace std;
using ll = long long;

void solve(){
    ll B,t1,a1,t2,a2; cin>>B>>t1>>a1>>t2>>a2;

    double k1 = 1.0*B;
    double k2 = k1/2;

    double cost1 = 0, cost2 = 0;
    if(1.0*a1/k1 <= (t2-t1)){
        cost1 = 1.0*a1/k1;
        cost2 = 1.0*a2/k1;
    }
    else{
        cost1 = t2-t1;
        a1 -= k1*(t2-t1);
        
        if(a1 <= a2){
            double cur = 1.0*a1/k2;
            cost1 += cur;
            cost2 += cur;
            a2 -= a1;
            cost2 += 1.0*a2/k1;

        }else{
            double cur = 1.0*a2/k2;
            cost1 += cur;
            cost2 += cur;
            a1 -= a2;
            cost1 += 1.0*a1/k1;
        }
    }

    cout<<cost1<<" "<<cost2<<'\n';

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout<<fixed<<setprecision(9);
    int T = 1; cin>>T;
    while(T--) solve();

    return 0;
}