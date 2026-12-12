/*
[문제] 제한된 비용의 단순 경로

N개의 정점과 M개의 방향 간선으로 구성된 그래프가 있다.
각 간선에는 양의 정수 가중치가 존재한다.

시작점 S에서 도착점 T까지 이동하려고 한다.

다음 조건을 모두 만족하는 경로의 개수를 구하라.

1. 정확히 K개의 간선을 사용해야 한다.
2. 사용한 간선의 가중치 합은 정확히 W여야 한다.
3. 동일한 정점을 두 번 방문할 수 없다.
4. T에 도달하면 해당 경로는 종료된다.

[입력]
N M S T K W

이후 M개의 줄에
u v w

u에서 v로 이동하는 비용이 w임을 의미한다.

[제한 조건]
2 <= N <= 18
1 <= K <= 10
S != T
1 <= w <= 100
1 <= W <= 1000
각 정점에서 나가는 간선은 최대 4개이다.
동일한 방향의 중복 간선은 존재하지 않는다.

[예제 입력]
5 6 1 5 3 7
1 2 2
2 3 2
3 5 3
1 4 1
4 3 3
2 5 5

[예제 출력]
2

[가능한 경로]
1 -> 2 -> 3 -> 5
1 -> 4 -> 3 -> 5

[시간복잡도]
O(N + M + 4^K)

[핵심]
DFS를 이용하여 모든 후보 경로를 탐색하되
가중치, 남은 이동 횟수 등을 이용해 가지치기한다.
*/

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int N, M, S, T, K, W;

struct Edge {
    int to;
    int weight;
};

vector<Edge> graph[19];

// 역방향 그래프
vector<int> reverseGraph[19];

bool visited[19];

int minDist[19];

long long answer = 0;

// 각 정점에서 T까지 필요한 최소 간선 개수 계산
void reverseBFS() {
    fill(minDist, minDist + 19, INF);

    queue<int> q;

    q.push(T);
    minDist[T] = 0;

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        for (int prev : reverseGraph[cur]) {
            if (minDist[prev] != INF)
                continue;

            minDist[prev] = minDist[cur] + 1;
            q.push(prev);
        }
    }
}

void dfs(int cur, int depth, int cost) {
    // 가중치가 모두 양수이므로 초과한 비용은 줄일 수 없다.
    if (cost > W)
        return;

    // 목적지까지 필요한 최소 간선 수가
    // 남은 이동 횟수보다 크면 정답이 될 수 없다.
    if (minDist[cur] > K - depth)
        return;

    // 목적지 도달
    if (cur == T) {
        if (depth == K && cost == W)
            answer++;

        return;
    }

    // 이동 횟수를 모두 사용했다면 종료
    if (depth == K)
        return;

    for (const Edge& e : graph[cur]) {
        int next = e.to;

        if (visited[next])
            continue;

        // 현재 경로에 정점을 추가
        visited[next] = true;

        dfs(next, depth + 1, cost + e.weight);

        // 다른 경로의 탐색을 위해 방문 정보 복구
        visited[next] = false;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> S >> T >> K >> W;

    for (int i = 0; i < M; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        graph[u].push_back({v, w});

        reverseGraph[v].push_back(u);
    }

    reverseBFS();

    visited[S] = true;

    dfs(S, 0, 0);

    cout << answer << '\n';

    return 0;
}