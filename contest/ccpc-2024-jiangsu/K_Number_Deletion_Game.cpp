#include<bits/stdc++.h>

using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;

    int mx = 0, mx_n = 0;

    for(int i=0; i<n; i++){
        int x; cin>>x;
        if(x > mx){
            mx = x;
            mx_n = 1;
        }else{
            if(x == mx){
                mx_n++;
            }
        }
    }

    if(mx_n & 1) cout<<"Alice";
    else cout<<"Bob";

    return 0;
}