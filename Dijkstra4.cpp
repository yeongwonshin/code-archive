/*
[문제] 연속 사용이 금지된 할인권

N개의 도시와 M개의 방향 도로가 존재한다.

각 도로를 통과할 때 서로 다른 통행료를 지불해야 한다.

1번 도시에서 N번 도시까지 이동하려고 한다.

최대 K개의 할인권을 사용할 수 있다.

할인권을 사용하면 해당 도로의 통행료가 0원이 된다.

단, 연속해서 두 도로에 할인권을 사용할 수 없다.

즉, 할인권을 사용한 직후에는 적어도 한 도로를
정상적인 통행료로 이동해야 한다.

목적지까지 이동하는 최소 비용을 구하라.

도달할 수 없다면 -1을 출력한다.

[입력]
N M K

이후 M개의 줄에
u v w

u에서 v로 이동하는 비용이 w임을 의미한다.

[제한 조건]
2 <= N <= 100,000
1 <= M <= 200,000
0 <= K <= 10
1 <= w <= 10^9

[예제 입력]
4 4 2
1 2 8
2 3 5
3 4 7
1 3 20

[예제 출력]
5

[예제 설명]
1 -> 2 : 할인권 사용, 비용 0
2 -> 3 : 정상 이동, 비용 5
3 -> 4 : 할인권 사용, 비용 0

총비용 = 5

[시간복잡도]
O((N + M) * (K + 1) * log((N + M) * (K + 1)))

[공간복잡도]
상태별 거리 배열: O(N * (K + 1))
그래프: O(N + M)
우선순위 큐는 추가 공간을 사용한다.

[핵심]
dist[node][used][last]

node : 현재 도시
used : 현재까지 사용한 할인권 개수
last : 직전 도로에서 할인권을 사용했는가?

동일한 도시라도 할인권 사용 횟수와
직전 사용 여부에 따라 다른 상태가 된다.
*/

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = 4'000'000'000'000'000'000LL;

struct Edge {
    int to;
    ll weight;
};

struct State {
    ll cost;//현재까지 지불한 누적 통행료
    int node;//현재 위치한 도시
    int used;//현재까지 사용한 할인권 개수
    int last;//직전 도로에서 할인권 사용했는지 여부

    // priority_queue를 최소 힙으로 동작하게 한다.
    bool operator<(const State& other) const {
        return cost > other.cost;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<vector<Edge>> graph(N + 1);

    for (int i = 0; i < M; i++) {
        int u, v;
        ll w;

        cin >> u >> v >> w;

        graph[u].push_back({v, w});
    }

    // node와 used를 하나의 인덱스로 변환
    auto index = [&](int node, int used) {
        return node * (K + 1) + used;
    };
/*이 코드는 원래 3차원 배열로 관리해야 할 
dist[node][used][last]를 2차원 형태로 압축하여 관리하기 위한 것이다.
node: 현재 도시 번호, used: 현재까지 사용한 할인권 개수, last: 직전 도로에서 사용했는지 여부*/

    // dist[index(node, used)][last]
    vector<array<ll, 2>> dist(
        (N + 1) * (K + 1),
        {INF, INF}
    );//벡터행 하나당 2개의 col이 있는 거나 다름 없다. 그리고 그 모든 원소를 INF로 초기화

    priority_queue<State> pq;

    dist[index(1, 0)][0] = 0;

    pq.push({0, 1, 0, 0});

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();

        // 이미 더 짧은 경로가 발견된 상태라면 무시
        if (cur.cost != dist[index(cur.node, cur.used)][cur.last])
            continue;
//cur.cost: 현재 PQ에서 꺼낸 상태에 저장된 누적 비용, 
//dist: 해당 상태에 도달하는 경로 중 지금까지 발견한 최소 누적 비용

        // 다익스트라에서 목적지가 최소 힙에서
        // 처음 유효하게 꺼내졌다면 최단 비용이다.
        if (cur.node == N) {
            cout << cur.cost << '\n';
            return 0;
        }

        for (const Edge& e : graph[cur.node]) {

            int next = e.to;

            // 경우 1: 할인권을 사용하지 않는다.
            ll nextCost = cur.cost + e.weight;

            if (nextCost < dist[index(next, cur.used)][0]) {

                dist[index(next, cur.used)][0] = nextCost;

                // 정상 이동했으므로 last는 0
                pq.push({
                    nextCost,
                    next,
                    cur.used,
                    0
                });
            }

            // 경우 2: 할인권을 사용한다.
            // 남은 할인권이 존재하고,
            // 직전 도로에서 할인권을 사용하지 않았어야 한다.
            if (cur.used < K && cur.last == 0) {

                int nextUsed = cur.used + 1;

                // 할인권을 사용하면 현재 도로의 비용은 0
                ll discountedCost = cur.cost;

                if (discountedCost <
                    dist[index(next, nextUsed)][1]) {

                    dist[index(next, nextUsed)][1] =
                        discountedCost;

                    pq.push({
                        discountedCost,
                        next,
                        nextUsed,
                        1
                    });
                }
            }
        }
    }

    cout << -1 << '\n';

    return 0;
}