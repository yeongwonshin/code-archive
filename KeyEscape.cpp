/*
[문제] 화재 속 열쇠 탈출

N × M 크기의 건물에서 사람이 탈출해야 한다.

각 칸은 다음 중 하나이다.

S : 사람의 시작점
T : 탈출 지점
. : 빈 공간
# : 벽
* : 불이 발생한 위치

a ~ f : 열쇠
A ~ F : 각각 대응하는 열쇠가 필요한 문

불은 여러 위치에서 동시에 발생할 수 있다.
1초마다 상하좌우로 한 칸씩 확산된다.

불은 벽(#)을 제외한 모든 칸으로 확산된다.
문은 불의 확산을 막지 못한다.

사람도 1초마다 상하좌우로 한 칸씩 이동한다.

열쇠를 획득하면 대응하는 문을 통과할 수 있다.
획득한 열쇠는 사라지지 않는다.

사람은 도착하려는 칸에 불이 이미 도착했거나
같은 시간에 도착한다면 이동할 수 없다.

탈출 지점까지 도달하는 최소 시간을 구하라.
불가능하면 -1을 출력한다.

[입력]
N M
N개의 건물 문자열

[제한 조건]
1 <= N, M <= 200
S와 T는 각각 하나씩 존재한다.
열쇠의 종류는 최대 6개이다.

[예제 입력]
3 5
S.aAT
.###.
*....

[예제 출력]
4

[시간복잡도]
O(N * M * 2^6)
*/

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int N, M;

string board[201];

// 각 칸에 불이 최초로 도착하는 시간
int fire[201][201];

// 사람의 위치 및 보유한 열쇠 상태
bool visited[201][201][64];

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

struct State {
    int x, y;
    int keys;
    int time;
};

bool inRange(int x, int y) {
    return x >= 0 && x < N && y >= 0 && y < M;
}

// 다중 출발점 BFS
void fireBFS() {
    queue<pair<int, int>> q;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            fire[i][j] = INF;

            if (board[i][j] == '*') {
                fire[i][j] = 0;

                // 모든 화재 발생 지점을 동시에 큐에 삽입
                q.push({i, j});
            }
        }
    }

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (!inRange(nx, ny))
                continue;

            if (board[nx][ny] == '#')
                continue;

            if (fire[nx][ny] != INF)
                continue;

            fire[nx][ny] = fire[x][y] + 1;

            q.push({nx, ny});
        }
    }
}

int escapeBFS(int sx, int sy) {
    queue<State> q;

    q.push({sx, sy, 0, 0});
    visited[sx][sy][0] = true;

    while (!q.empty()) {
        State cur = q.front();
        q.pop();

        if (board[cur.x][cur.y] == 'T')
            return cur.time;

        for (int d = 0; d < 4; d++) {
            int nx = cur.x + dx[d];
            int ny = cur.y + dy[d];

            if (!inRange(nx, ny))
                continue;

            char c = board[nx][ny];

            if (c == '#')
                continue;

            int nt = cur.time + 1;

            // 불보다 먼저 해당 칸에 도착해야 한다.
            if (nt >= fire[nx][ny])
                continue;

            int nk = cur.keys;

            // 문을 통과하기 위해 필요한 열쇠 검사
            if (c >= 'A' && c <= 'F') {
                int bit = 1 << (c - 'A');

                if (!(nk & bit))
                    continue;
            }

            // 새로운 열쇠 획득
            if (c >= 'a' && c <= 'f') {
                nk |= 1 << (c - 'a');
            }

            // 위치가 같아도 보유한 열쇠가 다르면 다른 상태
            if (visited[nx][ny][nk])
                continue;

            visited[nx][ny][nk] = true;

            q.push({nx, ny, nk, nt});
        }
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;

    int sx = 0, sy = 0;

    for (int i = 0; i < N; i++) {
        cin >> board[i];

        for (int j = 0; j < M; j++) {
            if (board[i][j] == 'S') {
                sx = i;
                sy = j;
            }
        }
    }

    fireBFS();

    cout << escapeBFS(sx, sy) << '\n';

    return 0;
}