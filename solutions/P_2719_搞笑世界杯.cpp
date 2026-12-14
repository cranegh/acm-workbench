#include<bits/stdc++.h>

using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin>>n;
    n/=2;

    double ans = 1.0*(n*(n-1))/(n*(2*n-1));
    cout<<ans<<endl;

    return 0;
}


// #include<cstdio>
// double f[1300][1300];
// int main(){int n;scanf("%d",&n);n/=2;f[1][1]=1;
// for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
// if(i==1&&j==1)continue;
// if(i==0||j==0)continue;
// f[i][j]=(f[i-1][j]+f[i][j-1])/2;}
// printf("%.4f",1-f[n][n]);}