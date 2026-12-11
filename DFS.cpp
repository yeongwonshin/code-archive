/*
[문제]
N개의 정점과 M개의 간선으로 이루어진 연결 무방향 그래프가
주어진다. 각 정점 v를 하나씩 제거한다고 가정할 때,
서로 도달할 수 없게 되는 나머지 정점 쌍의 개수를 구하라.

제거된 정점을 포함하는 쌍은 계산하지 않는다.
(a, b)와 (b, a)는 동일한 쌍이다.
각 정점의 제거는 독립적으로 이루어진다.

입력: N M
      이후 M개의 줄에 u v
출력: 1번부터 N번 정점까지 각각의 결과

1 <= N <= 200,000
0 <= M <= 500,000
정점 번호: 1 ~ N

시간복잡도: O(N + M)
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }

    vector<int> tin(n + 1, 0);
    vector<int> low(n + 1, 0);
    vector<int> parent(n + 1, 0);
    vector<int> parentEdge(n + 1, -1);
    vector<int> idx(n + 1, 0);

    vector<ll> sub(n + 1, 1);
    vector<ll> separated(n + 1, 0);
    vector<ll> ans(n + 1, 0);

    int timer = 0;

    stack<int> st;
    st.push(1);

    tin[1] = low[1] = ++timer;

    // 반복형 DFS
    while (!st.empty()) {
        int u = st.top();

        if (idx[u] < (int)adj[u].size()) {
            auto [v, id] = adj[u][idx[u]++];

            if (id == parentEdge[u])
                continue;

            if (tin[v] == 0) {
                parent[v] = u;
                parentEdge[v] = id;

                tin[v] = low[v] = ++timer;

                st.push(v);
            }
            else {
                low[u] = min(low[u], tin[v]);
            }
        }
        else {
            st.pop();

            int p = parent[u];

            if (p != 0) {
                sub[p] += sub[u];
                low[p] = min(low[p], low[u]);

                // 정점 p를 제거하면 분리되는 서브트리
                if (low[u] >= tin[p]) {
                    ans[p] += separated[p] * sub[u];
                    separated[p] += sub[u];
                }
            }

            ll remain = n - 1 - separated[u];

            ans[u] += separated[u] * remain;
        }
    }

    for (int i = 1; i <= n; i++)
        cout << ans[i] << '\n';

    return 0;
}