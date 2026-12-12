/*
[문제] 낮과 밤이 존재하는 미로

N × M 크기의 미로가 주어진다.

0은 이동할 수 있는 공간이고, 1은 벽이다.
(0, 0)에서 출발하여 (N-1, M-1)에 도달해야 한다.

다음과 같은 조건이 존재한다.

1. 상하좌우로 한 칸씩 이동할 수 있다.
2. 벽은 최대 K개까지 부술 수 있다.
3. 낮에만 벽을 부술 수 있다.
4. 한 번 이동할 때마다 낮과 밤이 바뀐다.
5. 제자리에서 한 번 기다릴 수도 있다.
6. 기다리는 것도 이동 횟수 1회로 계산한다.
7. 최초 상태는 낮이다.

목적지까지 도달하는 최소 이동 횟수를 구하라.
시작 칸은 이동 횟수에 포함하지 않는다.
도달할 수 없다면 -1을 출력한다.

[입력]
N M K
N개의 미로 문자열

[제한 조건]
1 <= N, M <= 300
0 <= K <= 10
시작점과 도착점은 항상 0이다.

[예제 입력]
1 4 2
0110

[예제 출력]
4

[시간복잡도]
O(N * M * K)  (K >= 1 기준)

[핵심]
같은 좌표라도 벽을 부순 횟수와 낮/밤에 따라
이후 이동 가능성이 달라진다.
*/

#include <bits/stdc++.h>
using namespace std;

int N, M, K;
string board[301];

// visited[x][y][broken][day]
// day = 1이면 낮, 0이면 밤
bool visited[301][301][11][2];

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

struct State {
    int x, y;
    int broken;
    int day;
    int dist;
};

int bfs() {
    queue<State> q;

    q.push({0, 0, 0, 1, 0});
    visited[0][0][0][1] = true;

    while (!q.empty()) {
        State cur = q.front();
        q.pop();

        // BFS에서 목적지에 처음 도달하면 최소 이동 횟수이다.
        if (cur.x == N - 1 && cur.y == M - 1)
            return cur.dist;

        // 이동하거나 기다리면 낮과 밤이 바뀐다.
        int nextDay = 1 - cur.day;

        for (int d = 0; d < 4; d++) {
            int nx = cur.x + dx[d];
            int ny = cur.y + dy[d];

            if (nx < 0 || nx >= N || ny < 0 || ny >= M)
                continue;

            int nb = cur.broken;

            if (board[nx][ny] == '1') {
                // 밤이거나 벽을 더 부술 수 없다면 이동 불가
                if (cur.day == 0 || nb == K)
                    continue;

                nb++;
            }

            if (visited[nx][ny][nb][nextDay])
                continue;

            visited[nx][ny][nb][nextDay] = true;

            q.push({
                nx, ny, nb,
                nextDay,
                cur.dist + 1
            });
        }

        // 제자리에서 기다리는 경우
        if (!visited[cur.x][cur.y][cur.broken][nextDay]) {
            visited[cur.x][cur.y][cur.broken][nextDay] = true;

            q.push({
                cur.x,
                cur.y,
                cur.broken,
                nextDay,
                cur.dist + 1
            });
        }
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> K;

    for (int i = 0; i < N; i++)
        cin >> board[i];

    cout << bfs() << '\n';

    return 0;
}