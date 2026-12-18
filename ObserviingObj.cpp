
#include <bits/stdc++.h>
using namespace std;

int N, M;

struct RGB {
    int r, g, b;
};

RGB A[1000][1000];
bool visited[1000][1000];

int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
//좌상단, 상단, 우상단, 좌측, 우측, 좌하단, 하단, 우하단
void bfs(int x, int y) {
    queue<pair<int, int>> q;

    q.push({x, y});
    visited[x][y] = true;

    RGB color = A[x][y];

    while (!q.empty()) {
        auto [cx, cy] = q.front();
        q.pop();

        for (int d = 0; d < 8; d++) {
            int nx = cx + dx[d];
            int ny = cy + dy[d];

            if (nx < 0 || nx >= N || ny < 0 || ny >= M)
                continue;

            if (visited[nx][ny])
                continue;

            if (A[nx][ny].r != color.r ||
                A[nx][ny].g != color.g ||
                A[nx][ny].b != color.b)
                continue;

            visited[nx][ny] = true;
            q.push({nx, ny});
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> A[i][j].r
                >> A[i][j].g
                >> A[i][j].b;
        }
    }

    int ans = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (!visited[i][j]) {
                bfs(i, j);
                ans++;
            }
        }
    }

    cout << ans << '\n';

    return 0;
}

//이 문제는 탐색 순서가 중요한 것이 아니라, 시작 정점에서 도달할 수 있는 모든 정점을 
//찾는 것이 중요하기 때문에 DFS로도 풀 수 있다.
/*#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int N, M;
struct RGB{
    int r, g, b;
};
int dx[] = {-1, -1, -1, 1, 1, 1, 0, 0};
int dy[]={-1, 0, 1, -1, 0, 1, -1, 1};
vector<vector<int>> visited;
int ans =0;
vector<vector<RGB>> rgbs;

void dfs(int sx, int sy){
   visited[sx][sy]=1;
   RGB R = rgbs[sx][sy];
for(int i=0;i<8;i++){
    int nx = sx+ dx[i]; int ny = sy+ dy[i];
    if(nx<0||nx>=N||ny<0||ny>=M)continue;

    if(visited[nx][ny])continue;
    RGB cur = rgbs[nx][ny];

    if(R.r!=cur.r||R.g!=cur.g||R.b!=cur.b)continue;
   dfs(nx, ny);
}

}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
   cin>>N>>M;
   rgbs.resize(N, vector<RGB>(M));
   visited.resize(N, vector<int>(M));
   for(int i =0;i<N;i++){
    for(int j=0;j<M;j++){
      cin>>rgbs[i][j].r >>rgbs[i][j].g>>rgbs[i][j].b; 
    }
   }
   for(int i =0;i<N;i++){
      for(int j=0;j<M;j++){
        if(!visited[i][j]){
            dfs(i, j);
            ans++;
        }
      }
   }
   cout<<ans<<'\n';
    
   
    return 0;
}





*/