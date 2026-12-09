/*
[문제] 강제 도로를 포함한 최소 비용 도로망

N개의 도시와 M개의 양방향 도로가 존재한다.
각 도로는 두 도시 u, v를 연결하며 건설 비용은 w이다.

모든 도시가 서로 연결되도록 N-1개의 도로를 건설하려고 한다.

단, 정부는 M개의 도로 각각에 대해 해당 도로를 반드시
건설해야 한다는 조건을 부여하려고 한다.

각 도로 i에 대하여, i번째 도로를 반드시 포함하면서
모든 도시를 연결하는 최소 건설 비용을 구하시오.

[입력]
첫째 줄에 도시의 수 N과 도로의 수 M이 주어진다.
이후 M개의 줄에 u, v, w가 주어진다.

[제약 조건]
2 <= N <= 200,000
N-1 <= M <= 200,000
1 <= u, v <= N
u != v
1 <= w <= 1,000,000,000

모든 도시는 연결 가능함이 보장된다.
동일한 두 도시를 연결하는 여러 도로가 존재할 수 있다.

[출력]
입력된 도로 순서대로 각 도로를 반드시 포함할 때의
최소 도로망 건설 비용을 한 줄씩 출력한다.

[입력 예시]
5 7
1 2 1
2 3 2
3 4 3
4 5 4
1 5 7
2 4 5
1 3 6

[출력 예시]
10
10
10
10
13
12
14

[시간 제한]
2초
*/

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int LOG = 20;

struct Edge {
    int u, v, w, id;
};

int findRoot(int x, vector<int>& parent) {
    if (parent[x] == x)
        return x;

    return parent[x] = findRoot(parent[x], parent);
}

bool unite(int a, int b, vector<int>& parent,
           vector<int>& sz) {

    a = findRoot(a, parent);
    b = findRoot(b, parent);

    if (a == b)
        return false;

    if (sz[a] < sz[b])
        swap(a, b);

    parent[b] = a;
    sz[a] += sz[b];

    return true;
}

// MST에서 u와 v를 연결하는 경로의 최대 간선 비용
int getMaxEdge(int u, int v,
               const vector<int>& depth,
               const vector<vector<int>>& up,
               const vector<vector<int>>& mx) {

    int result = 0;

    // u가 더 깊은 정점이 되도록 설정
    if (depth[u] < depth[v])
        swap(u, v);

    int diff = depth[u] - depth[v];

    // 두 정점의 깊이를 일치시킨다.
    for (int k = LOG - 1; k >= 0; k--) {
        if (diff & (1 << k)) {
            result = max(result, mx[k][u]);
            u = up[k][u];
        }
    }

    if (u == v)
        return result;

    // 공통 조상 바로 아래까지 이동
    for (int k = LOG - 1; k >= 0; k--) {
        if (up[k][u] != up[k][v]) {
            result = max(result, mx[k][u]);
            result = max(result, mx[k][v]);

            u = up[k][u];
            v = up[k][v];
        }
    }

    // 공통 조상과 연결된 마지막 간선
    result = max(result, mx[0][u]);
    result = max(result, mx[0][v]);

    return result;
}

vector<long long> roadNetwork(int N, vector<Edge>& roads) {

    int M = roads.size();

    vector<int> parent(N + 1);
    vector<int> sz(N + 1, 1);

    vector<bool> used(M, false);

    vector<vector<pair<int, int>>> tree(N + 1);

    for (int i = 1; i <= N; i++)
        parent[i] = i;

    sort(roads.begin(), roads.end(),
         [](const Edge& a, const Edge& b) {
             return a.w < b.w;
         });

    long long mstCost = 0;
    int cnt = 0;

    // 1. Kruskal 알고리즘으로 MST 구성
    for (const auto& road : roads) {

        int u = road.u;
        int v = road.v;
        int w = road.w;

        if (unite(u, v, parent, sz)) {

            mstCost += w;
            used[road.id] = true;

            tree[u].push_back({v, w});
            tree[v].push_back({u, w});

            cnt++;
        }

        if (cnt == N - 1)
            break;
    }

    // 2. Binary Lifting에 필요한 배열
    vector<int> depth(N + 1, 0);

    vector<vector<int>> up(
        LOG, vector<int>(N + 1, 0));

    vector<vector<int>> mx(
        LOG, vector<int>(N + 1, 0));

    // 3. 반복형 DFS로 부모, 깊이, 간선 비용 저장
    vector<int> st;

    st.push_back(1);
    up[0][1] = 1;

    while (!st.empty()) {

        int u = st.back();
        st.pop_back();

        for (const auto& edge : tree[u]) {

            int v = edge.first;
            int w = edge.second;

            if (v == up[0][u])
                continue;

            depth[v] = depth[u] + 1;
            up[0][v] = u;
            mx[0][v] = w;

            st.push_back(v);
        }
    }

    // 4. Binary Lifting 테이블 구성
    for (int k = 1; k < LOG; k++) {
        for (int v = 1; v <= N; v++) {

            int mid = up[k - 1][v];

            up[k][v] = up[k - 1][mid];

            mx[k][v] = max(
                mx[k - 1][v],
                mx[k - 1][mid]
            );
        }
    }

    vector<long long> answer(M);

    // 5. 각 도로를 강제로 포함하는 최소 비용 계산
    for (const auto& road : roads) {

        if (used[road.id]) {

            answer[road.id] = mstCost;

        } else {

            int maxEdge = getMaxEdge(
                road.u, road.v, depth, up, mx
            );

            answer[road.id] =
                mstCost + road.w - maxEdge;
        }
    }

    return answer;
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<Edge> roads(M);

    for (int i = 0; i < M; i++) {

        cin >> roads[i].u
            >> roads[i].v
            >> roads[i].w;

        roads[i].id = i;
    }

    vector<long long> answer = roadNetwork(N, roads);

    for (long long x : answer)
        cout << x << '\n';

    return 0;
}