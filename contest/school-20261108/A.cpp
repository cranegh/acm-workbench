#include<bits/stdc++.h>

using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m,k; cin>>n>>m>>k;
    string a; cin>>a;
    string b; cin>>b;

    int cnta = 0, cntb = 0;
    for(char ch : a){
        if(ch == '1') cnta++;
    }
    for(char ch : b){
        if(ch == '1') cntb++;
    }
    int ans = min(cnta,cntb);
    
    int ka = 0, kb = 0;
    int j = k-1;
    for(int i=0; i<k; i++){
        if(a[i] == '1') ka++;
        if(b[i] == '1') kb++;
    }

    int cura = ka;
    for(int i=0; j+1<a.length(); i++,j++){
        if(a[j+1] == '1') cura++;
        if(a[i] == '1') cura--;
        
        if(cura < ka) ka = cura;
    }
    
    j = k-1;
    int curb = kb;
    for(int i=0; j+1<b.length(); i++,j++){
        if(b[j+1] == '1') curb++;
        if(b[i] == '1') curb--;
        
        if(curb < kb) kb = curb;
    }

    if(ka>ans || kb>ans) ans = -1;

    cout<<ans<<'\n';
    return 0;
}