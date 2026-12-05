#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

int N, M, V;
int graph[1001][1001];
bool visited[1001];

void dfs(int x) {
    visited[x] = true;
    cout << x << ' ';

    for (int i = 1; i <= N; i++) {
        if (graph[x][i] && !visited[i]) {
            dfs(i);
        }
    }
}

void bfs(int start) {
    queue<int> q;
    fill(visited, visited + 1001, false);

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        cout << cur << ' ';

        for (int i = 1; i <= N; i++) {
            if (graph[cur][i] && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> V;

    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;

        graph[a][b] = 1;
        graph[b][a] = 1;
    }

    dfs(V);
    cout << '\n';

    bfs(V);
    cout << '\n';

    return 0;
}