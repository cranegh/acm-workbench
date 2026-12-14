#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 300005;
const ll INF = 0x3f3f3f3f3f3f3f3f;
int prea[N], preb[N], prec[N];

bool check(int r, int l){
    bool a = prea[r] - prea[l];
    bool b = preb[r] - preb[l];
    bool c = prec[r] - prec[l];

    if(a && b && c) return true;
    else return false;
}

int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    int n; cin>>n;
    string s; cin>>s;

    for(int i=1; i<=n; i++){
        prea[i] = prea[i-1] + (s[i-1] == 'A');
        preb[i] = preb[i-1] + (s[i-1] == 'B');
        prec[i] = prec[i-1] + (s[i-1] == 'C');
    }

    ll ans = 0;
    for(int i=1; i<=n-4; i++){
        if(prea[i] && preb[i] && prec[i]){

            int l=i, r=n;
            while(l+1!=r){
                int mid = (l+r)/2;

                if(check(mid,i)) r = mid;
                else l = mid;
            } 
            int ans1 =  r;
            
            l=i, r=n;
            while(l+1!=r){
                int mid = (l+r)/2;

                if(check(n,mid)) l = mid;
                else r = mid;
            } 
            int ans2 =  l;


            ll res = 1ll*max(0,ans2-ans1+1);
            ans += res;

        }
    }

    cout<<ans<<endl;
    
    return 0;
}