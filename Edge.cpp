/*
[문제]
N개의 정점과 M개의 양의 가중치 방향 간선이 주어진다.
S에서 T로 가는 모든 최단 경로를 구한다고 할 때,
그중 하나에라도 포함되는 간선을 모두 제거한다.
제거 후 S에서 T까지의 새로운 최단 거리를 구하라.
경로가 존재하지 않으면 -1을 출력한다.
동일한 두 정점 사이에 여러 간선이 존재할 수 있다.

입력: N M S T
      이후 M개의 줄에 u v w
출력: 간선 제거 후 최단 거리

2 <= N <= 200,000
1 <= M <= 500,000
1 <= w <= 1,000,000,000
정점 번호: 1 ~ N, S != T

시간복잡도: O((N + M) log(N + M))
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <algorithm>
using namespace std;

using ll = long long;
const ll INF = (1LL << 60);

struct Edge {
    int u, v;
    ll w;
};

int N, M, S, T;

vector<Edge> edges;
vector<vector<int>> adj, rev;
vector<bool> removed;

vector<ll> dijkstra(int start, bool reverse) {
    vector<ll> dist(N + 1, INF);

    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u])
            continue;

        const auto& graph = reverse ? rev : adj;

        for (int id : graph[u]) {
            if (removed[id])
                continue;

            int v = reverse ? edges[id].u : edges[id].v;
            ll w = edges[id].w;

            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> S >> T;

    adj.resize(N + 1);
    rev.resize(N + 1);
    removed.resize(M, false);

    for (int i = 0; i < M; i++) {
        int u, v;
        ll w;

        cin >> u >> v >> w;

        edges.push_back({u, v, w});

        adj[u].push_back(i);
        rev[v].push_back(i);
    }

    vector<ll> ds = dijkstra(S, false);
    vector<ll> dt = dijkstra(T, true);

    if (ds[T] == INF) {
        cout << -1 << '\n';
        return 0;
    }

    // 모든 최단 경로에 포함되는 간선 제거
    for (int i = 0; i < M; i++) {
        auto [u, v, w] = edges[i];

        if (ds[u] == INF || dt[v] == INF)
            continue;

        if (ds[u] + w + dt[v] == ds[T])
            removed[i] = true;
    }

    vector<ll> result = dijkstra(S, false);

    cout << (result[T] == INF ? -1 : result[T]) << '\n';

    return 0;
}