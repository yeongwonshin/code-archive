/*백준 7562번 — 나이트의 이동은 BFS의 대표적인 기본 문제입니다.

체스판 위에서 나이트가 현재 위치에서 목표 위치까지 가는 데 필요한 최소 이동 횟수를 구하는 문제입니다.

문제 상황

체스판 크기가 l × l입니다.

예를 들어 l = 8이면 일반 체스판처럼 좌표는 다음 범위를 가집니다.

0 <= x < 8
0 <= y < 8

입력으로 다음이 주어집니다.

현재 나이트 위치: startX, startY
목표 위치: targetX, targetY

나이트는 한 번에 다음 8방향 중 하나로 이동할 수 있습니다.

(-2, -1), (-2, +1)
(-1, -2), (-1, +2)
(+1, -2), (+1, +2)
(+2, -1), (+2, +1)

목표는 현재 위치에서 목표 위치까지 가는 최소 이동 횟수를 구하는 것입니다.
*/
#include <bits/stdc++.h>
using namespace std;

// 나이트가 이동할 수 있는 8가지 방향
int dx[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
int dy[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

int bfs(int n, int sx, int sy, int tx, int ty) {
    vector<vector<int>> dist(n, vector<int>(n, -1));

    queue<pair<int, int>> q;

    dist[sx][sy] = 0;
    q.push({sx, sy});

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        // 목표 지점에 도착한 경우
        if (x == tx && y == ty)
            return dist[x][y];

        for (int i = 0; i < 8; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            // 체스판 범위를 벗어나는 경우
            if (nx < 0 || nx >= n || ny < 0 || ny >= n)
                continue;

            // 이미 방문한 경우
            if (dist[nx][ny] != -1)
                continue;

            dist[nx][ny] = dist[x][y] + 1;

            q.push({nx, ny});
        }
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n, sx, sy, tx, ty;

        cin >> n;
        cin >> sx >> sy;
        cin >> tx >> ty;

        cout << bfs(n, sx, sy, tx, ty) << '\n';
    }

    return 0;
}