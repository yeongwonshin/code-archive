/*문제 1. 장애물을 뛰어넘는 미로
문제 설명
N×M 크기의 미로가 주어진다.
- 1은 이동할 수 있는 칸, 0은 이동할 수 없는 칸이다.
- 상하좌우로 한 번에 1칸 또는 K칸 이동할 수 있다.
- K칸 이동할 때 중간에 있는 장애물을 뛰어넘을 수 있다.
- 단, 도착하는 칸은 반드시 1이어야 한다.
- 출발점 (1, 1)에서 도착점 (N, M)까지의 최소 이동 횟수를 구하시오.
- 도달할 수 없으면 -1을 출력한다.
입력 예시
3 5 2
10101
00000
10101

출력 예시
3
*/

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <utility>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> maze(n, vector<int>(m));
    vector<vector<int>> dist(n, vector<int>(m, -1));

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    string line;

    for (int i = 0; i < n; i++) {
        cin >> line;

        for (int j = 0; j < m; j++)
            maze[i][j] = line[j] - '0';
    }

    queue<pair<int, int>> q;

    dist[0][0] = 0;
    q.push({0, 0});

    int steps[2] = {1, k};

    while (!q.empty()) {
        int x = q.front().first;
        int y = q.front().second;

        q.pop();

        for (int d = 0; d < 4; d++) {

            for (int s = 0; s < 2; s++) {

                int nx = x + dx[d] * steps[s];
                int ny = y + dy[d] * steps[s];

                if (nx < 0 || nx >= n ||
                    ny < 0 || ny >= m)
                    continue;

                if (maze[nx][ny] == 0)
                    continue;

                if (dist[nx][ny] != -1)
                    continue;

                dist[nx][ny] = dist[x][y] + 1;

                q.push({nx, ny});
            }
        }
    }

    cout << dist[n-1][m-1] << '\n';

    return 0;
}
