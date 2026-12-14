#include<bits/stdc++.h>

using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;

    vector<ll> a(n);
    vector<int> c(n);
    
    for(int i=0; i<n; i++) cin>>a[i]; 
    for(int i=0; i<n; i++) cin>>c[i];

    ll tar = 7;
    
    bool ok = true;
    multiset<ll> S10, S11;
    for(int i=0; i<n; i++){
        if(c[i] == 0){
            if(S11.empty()){
                S10.insert(a[i]);
            }else{
                auto it = S11.lower_bound(tar-a[i]);
                if(it == S11.end()){
                    ok = false;
                    break;
                }else{
                    S11.erase(it);
                }
            }
        }else{
            if(S10.empty()){
                S11.insert(a[i]);
            }else{
                auto it = S10.lower_bound(tar-a[i]);
                if(it == S10.end()){
                    ok = false;
                    break;
                }else{
                    S10.erase(it);
                }
            }
        }
        for(ll x : S10) cerr<<x;
        cerr<<" ";
        for(ll x : S11) cerr<<x;
        cerr<<'\n';
    }

    


    return 0;
}