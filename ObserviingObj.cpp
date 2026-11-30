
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