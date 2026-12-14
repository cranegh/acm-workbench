#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 105;
string s[N];

int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    int n,m; cin>>n>>m;
    for(int i=0; i<n; i++){
        cin>>s[i];
    }

    int ans = 0;
    for(int i=0; i<n; i++){
        bool res = true;
        ans = i;
        for(int j=0; j<m; j++){
            if(s[i][j] == 'o'){
                res = false;
                break;
            }
        }
        if(res){
            cout<<"Faucet "<<ans+1<<endl;
        }
    }
    
    for(int i=0; i<m; i++){
        bool res = true;
        ans = i;
        for(int j=0; j<n; j++){
            if(s[j][i] == 'o'){
                res = false;
                break;
            }
        }
        if(res){
            cout<<"Drain "<<ans+1<<endl;
        }
    }

    return 0;
}