#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 105;
int a[N], tmp[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,q; cin>>n>>q;
    for(int i=1; i<=n; i++) a[i] = i;

    for(int i=0; i<q; i++){
        int k; cin>>k;
        for(int j=1; j<=k; j++) tmp[j] = -a[k-j+1];
        for(int j=k+1; j<=n; j++) tmp[j] = a[j];

        for(int j=1; j<=n; j++) a[j] = tmp[j];
    } 

    for(int i=1; i<=n; i++) cout<<a[i]<<'\n';

    return 0;
}