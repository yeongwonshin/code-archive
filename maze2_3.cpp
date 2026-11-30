/*문제 3. 숫자 점프 미로
문제 설명
N×M 크기의 미로가 주어지며, 각 칸에는 0부터 9까지의 정수가 적혀 있다.
- 0은 이동할 수 없는 칸을 의미한다.
- 현재 칸에 적힌 숫자가 X라면 상하좌우로 정확히 X칸을 이동해야 한다.
- X보다 적거나 많은 칸을 이동할 수 없다.
- 중간에 있는 장애물은 뛰어넘을 수 있다.
- 도착하는 칸의 숫자는 반드시 0보다 커야 한다.
- 출발점에서 도착점까지의 최소 이동 횟수를 구하시오.
- 도달할 수 없으면 -1을 출력한다.
입력 예시
3 4
2021
0000
1201

출력 예시
3*/

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <utility>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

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

        int jump = maze[x][y];

        for (int d = 0; d < 4; d++) {

            int nx = x + dx[d] * jump;
            int ny = y + dy[d] * jump;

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

    cout << dist[n-1][m-1] << '\n';

    return 0;
}
