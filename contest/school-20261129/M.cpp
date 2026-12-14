#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 110;
int l[N][N], t[N][N], y[N][N];
int mon[N][N];
int dx[4] = {-1,0,0,1};
int dy[4] = {0,-1,1,0};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m,k; cin>>n>>m>>k;
    for(int i=0; i<k; i++){
        int r,c; cin>>r>>c;
        mon[r][c] = -1;
        cin>>l[r][c]>>t[r][c]>>y[r][c];
    }

    int p; cin>>p;
    int L = 0, T = 0, Y = 0;
    for(int i=0; i<p; i++){
        char op; cin>>op;
        int x; cin>>x;
        if(op == 'L') L += x;
        if(op == 'T') T += x;
        if(op == 'Y') Y += x;

        vector<int> xx;
        vector<int> yy;
        for(int i=1; i<=n; i++){
            for(int j=1; j<=m; j++){
                if(mon[i][j] == 1) continue;
                if(mon[i][j] == 0) continue;


                if(l[i][j] <= L || t[i][j] <= T || y[i][j] <= Y){
                    mon[i][j] = 1;
                    xx.push_back(i);
                    yy.push_back(j);
                }
            }
        }

        for(int i=0; i<xx.size(); i++){
            for(int k=0; k<4; k++){
                int nx = xx[i] + dx[k];
                int ny = yy[i] + dy[k];
    
                if(mon[nx][ny] == -1) mon[nx][ny] = 1;
            }
        }
    }

    string ans = "END";
    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            if(mon[i][j] == -1){
                ans = "AGAIN";
                break;
            }
        }
    }
    
    cout<<ans<<'\n';

    return 0;
}