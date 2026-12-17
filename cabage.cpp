#include <iostream>
#include <vector>
using namespace std;

int M, N, K;

vector<vector<int>> field;
vector<vector<int>> visited;

vector<int> dy = {-1, 1, 0, 0};
vector<int> dx = {0, 0, -1, 1};

void dfs(int y, int x) {
    visited[y][x] = 1;

    for (int d = 0; d < 4; d++) {
        int ny = y + dy[d];
        int nx = x + dx[d];

        if (ny < 0 || ny >= N || nx < 0 || nx >= M) continue;
        if (field[ny][nx] == 0) continue;
        if (visited[ny][nx]) continue;

        dfs(ny, nx);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        cin >> M >> N >> K;

        field.assign(N, vector<int>(M, 0));
        visited.assign(N, vector<int>(M, 0));

        for (int i = 0; i < K; i++) {
            int x, y;
            cin >> x >> y;
            field[y][x] = 1;
        }

        int answer = 0;

        for (int y = 0; y < N; y++) {
            for (int x = 0; x < M; x++) {
                if (field[y][x] == 1 && !visited[y][x]) {
                    dfs(y, x);
                    answer++;
                }
            }
        }

        cout << answer << '\n';
    }

    return 0;
}