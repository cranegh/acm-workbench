#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 2005;
const ll INF = 0x3f3f3f3f3f3f3f3f;

int n,m;
ll w;
ll dis1[N][N], dis2[N][N];
ll a[N][N];
int dx[] = {0, -1, 0, 1};
int dy[] = {-1, 0, 1, 0};
struct point{
    int x,y;
};

void bfs(int x, int y, ll dis[N][N]){
    queue<point> q;
    q.push({x,y});
    dis[x][y] = 0;

    while(!q.empty()){
        auto [x,y] = q.front();
        q.pop();

        for(int i=0; i<4; i++){
            int nx = x + dx[i];
            int ny = y + dy[i];

            if(nx < 1 || nx > n || ny < 1 || ny > m) continue;
            if(a[nx][ny] == -1) continue;
            if(dis[nx][ny] != INF) continue;

            dis[nx][ny] = dis[x][y] + 1;
            q.push({nx,ny});
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m>>w;

    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            cin>>a[i][j];
        }
    }

    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            dis1[i][j] = INF;
            dis2[i][j] = INF;
        }
    }

    dis1[1][1] = 0, dis2[n][m] = 0;

    bfs(1,1,dis1);
    bfs(n,m,dis2);

    assert(dis1[n][m] == dis2[1][1]);
    ll ans = INF;
    if(dis1[n][m] != INF) ans = dis1[n][m]*w;

    ll best1 = INF, best2 = INF;
    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            if(a[i][j] <= 0) continue;

            if(dis1[i][j] != INF) best1 = min(best1,a[i][j]+w*dis1[i][j]);
            if(dis2[i][j] != INF) best2 = min(best2,a[i][j]+w*dis2[i][j]);
        }
    }

    if(best1 != INF && best2 != INF)
    ans = min(ans,best1+best2);

    if(ans == INF) ans = -1;
    cout<<ans<<endl;

    return 0;

}