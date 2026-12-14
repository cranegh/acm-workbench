#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 35;
const int K = 16;
int a[N][N];

int n,m,k;
int len[K], floorcnt[K], maxrow[K];
int support[K][K];

int topmask = 0;

bool check(int mask){
    if((mask & topmask) == 0) return false;

    for(int i=1; i<=k; i++){
        if(!(mask&(1<<(i-1)))) continue;

        int cnt = floorcnt[i];

        for(int j=1; j<=k; j++){
            if(j!=i && mask&(1<<(j-1))) cnt += support[i][j];
        }
        
        if(cnt < (len[i]+1)/2) return false;
    }

    return true;
}

int main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);

    cin>>n>>m;

    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            cin>>a[i][j];
            k = max(k,a[i][j]);
        }
    }

    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            int id = a[i][j];

            if(id == 0) continue;
            maxrow[id] = max(maxrow[id],i);
        }
    }
    
    int top = n+1;
    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            if(a[i][j] > 0){
                top = i;
                break;
            }
        }
        if(top != n+1) break;
    }

    for(int j=1; j<=m; j++){
        int id = a[top][j];

        if(id > 0){
            topmask |= (1<<(id-1));
        }
    }

    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            int id = a[i][j];

            if(id == 0) continue;
            if(i != maxrow[id]) continue;

            len[id]++;

            if(i == n){
                floorcnt[id]++;
            }else{
                int x = a[i+1][j];

                if(x>0) support[id][x]++;
            }
        }
    }

    int ans = 0;
    for(int mask = 0; mask<(1<<k); mask++){
        if(check(mask)){
            int res = k - __builtin_popcount(mask);
            ans = max(ans,res);
        }
    }

    cout<<ans<<'\n';

    return 0;
}

