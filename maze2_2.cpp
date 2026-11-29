/*문제 2. 최대 K칸까지 이동하는 미로
문제 설명
N×M 크기의 미로가 주어진다.
- 1은 이동할 수 있는 칸, 0은 장애물이다.
- 상하좌우로 한 번에 최소 1칸, 최대 K칸 이동할 수 있다.
- 한 번의 이동 중 방향을 변경할 수 없다.
- 장애물을 뛰어넘을 수 없다.
- 몇 칸을 이동하든 한 번의 이동으로 계산한다.
- 출발점에서 도착점까지의 최소 이동 횟수를 구하시오.
- 도달할 수 없으면 -1을 출력한다.
제한 조건은 \(1\leq N,M,K\leq100\)이며, 출발점과 도착점은 이동 가능한 칸이다.

입력 예시
3 5 3
11111
00001
11111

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

    while (!q.empty()) {
        int x = q.front().first;
        int y = q.front().second;

        q.pop();

        for (int d = 0; d < 4; d++) {

            for (int s = 1; s <= k; s++) {

                int nx = x + dx[d] * s;
                int ny = y + dy[d] * s;

                if (nx < 0 || nx >= n ||
                    ny < 0 || ny >= m)
                    break;

                if (maze[nx][ny] == 0)
                    break;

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
