/*
[문제] 도로 폐쇄에 대비한 최소 비용 도로망

N개의 도시와 M개의 양방향 도로가 존재한다.
각 도로는 두 도시 u, v를 연결하며 건설 비용은 w이다.

정부는 N-1개의 도로를 건설하여 모든 도시가
서로 연결되도록 하려고 한다.

그러나 자연재해 등의 이유로 특정 도로 하나가
건설 불가능해질 수 있다.

각 도로 i에 대하여, i번째 도로를 사용할 수 없다는
조건에서 모든 도시를 연결하는 최소 건설 비용을 구하시오.

모든 도시를 연결할 수 없다면 -1을 출력한다.

각 도로의 폐쇄는 독립적인 사건이다.
즉, 이전에 폐쇄된 도로는 다음 계산에 영향을 주지 않는다.

[입력]
첫째 줄에 N과 M이 주어진다.
이후 M개의 줄에 u, v, w가 주어진다.

[제약 조건]
2 <= N <= 200,000
N-1 <= M <= 200,000
1 <= u, v <= N
u != v
1 <= w <= 1,000,000,000

도로를 폐쇄하기 전에는 모든 도시가 연결 가능하다.
동일한 두 도시를 연결하는 여러 도로가 존재할 수 있다.

[출력]
각 도로를 사용할 수 없을 때의 최소 건설 비용을
입력된 도로 순서대로 한 줄씩 출력한다.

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
15
13
12
13
10
10
10

[시간 제한]
3초 (가상 문제)
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <utility>

using namespace std;

const int INF = INT_MAX;

struct Edge {
    int u, v, w, id;
};

// Union-Find: 경로 압축
int findRoot(int x, vector<int>& parent) {
    if (parent[x] == x)
        return x;

    return parent[x] = findRoot(parent[x], parent);
}

// Union by Size
bool unite(int a, int b,
           vector<int>& parent,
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

// 구간 최솟값 갱신 + 특정 위치 조회
class SegmentTree {
private:
    int base;
    vector<int> tree;

public:
    SegmentTree(int n) {
        base = 1;

        while (base < n)
            base *= 2;

        tree.assign(base * 2, INF);
    }

    // [l, r] 범위의 모든 위치에 대해
    // 기존 값과 value 중 작은 값을 적용
    void update(int l, int r, int value) {

        if (l > r)
            return;

        l += base;
        r += base;

        while (l <= r) {

            if (l % 2 == 1) {
                tree[l] = min(tree[l], value);
                l++;
            }

            if (r % 2 == 0) {
                tree[r] = min(tree[r], value);
                r--;
            }

            l /= 2;
            r /= 2;
        }
    }

    // 특정 위치의 최종 최솟값 조회
    int query(int p) {

        int result = INF;
        p += base;

        while (p > 0) {
            result = min(result, tree[p]);
            p /= 2;
        }

        return result;
    }
};

vector<long long> roadNetwork(int N,
                              vector<Edge>& roads) {

    int M = roads.size();

    vector<int> dsuParent(N + 1);
    vector<int> sz(N + 1, 1);

    vector<bool> used(M, false);

    // {인접 정점, 간선 ID}
    vector<vector<pair<int, int>>> tree(N + 1);

    for (int i = 1; i <= N; i++)
        dsuParent[i] = i;

    sort(roads.begin(), roads.end(),
         [](const Edge& a, const Edge& b) {
             return a.w < b.w;
         });

    long long mstCost = 0;
    int cnt = 0;

    // 1. Kruskal 알고리즘으로 MST 구성
    for (const auto& e : roads) {

        if (unite(e.u, e.v, dsuParent, sz)) {

            mstCost += e.w;
            used[e.id] = true;

            tree[e.u].push_back({e.v, e.id});
            tree[e.v].push_back({e.u, e.id});

            cnt++;
        }

        if (cnt == N - 1)
            break;
    }

    if (cnt != N - 1)
        return vector<long long>(M, -1);

    // 2. HLD에 필요한 배열
    vector<int> parent(N + 1, 0);
    vector<int> depth(N + 1, 0);
    vector<int> subtree(N + 1, 1);
    vector<int> heavy(N + 1, -1);

    vector<int> head(N + 1);
    vector<int> pos(N + 1);

    // MST 간선에 대응하는 자식 정점
    vector<int> edgeChild(M, -1);

    // 3. 반복형 DFS
    vector<int> order;
    vector<int> st;

    st.push_back(1);

    while (!st.empty()) {

        int u = st.back();
        st.pop_back();

        order.push_back(u);

        for (const auto& e : tree[u]) {

            int v = e.first;
            int id = e.second;

            if (v == parent[u])
                continue;

            parent[v] = u;
            depth[v] = depth[u] + 1;

            edgeChild[id] = v;

            st.push_back(v);
        }
    }

    // 4. Subtree 크기 및 Heavy Child 계산
    for (int i = (int)order.size() - 1; i >= 0; i--) {

        int u = order[i];
        int largest = 0;

        for (const auto& e : tree[u]) {

            int v = e.first;

            if (parent[v] != u)
                continue;

            subtree[u] += subtree[v];

            if (subtree[v] > largest) {
                largest = subtree[v];
                heavy[u] = v;
            }
        }
    }

    // 5. Heavy-Light Decomposition
    int timer = 0;

    vector<pair<int, int>> chains;

    chains.push_back({1, 1});

    while (!chains.empty()) {

        int u = chains.back().first;
        int h = chains.back().second;

        chains.pop_back();

        // Heavy Child를 따라 하나의 Chain 구성
        while (u != -1) {

            head[u] = h;
            pos[u] = timer++;

            for (const auto& e : tree[u]) {

                int v = e.first;

                if (parent[v] != u)
                    continue;

                if (v == heavy[u])
                    continue;

                // Light Child는 새로운 Chain의 시작
                chains.push_back({v, v});
            }

            u = heavy[u];
        }
    }

    SegmentTree seg(N);

    // 6. 두 정점 사이의 모든 MST 간선 갱신
    auto updatePath = [&](int u, int v, int w) {

        while (head[u] != head[v]) {

            if (depth[head[u]] < depth[head[v]])
                swap(u, v);

            seg.update(pos[head[u]], pos[u], w);

            u = parent[head[u]];
        }

        // 이제 두 정점은 동일한 Chain에 존재
        if (depth[u] > depth[v])
            swap(u, v);

        // u는 공통 조상이므로 u의 부모 간선은 제외
        seg.update(pos[u] + 1, pos[v], w);
    };

    // 7. MST에 포함되지 않은 모든 간선을 이용하여
    // 각 MST 간선의 최소 대체 비용 계산
    for (const auto& e : roads) {

        if (used[e.id])
            continue;

        updatePath(e.u, e.v, e.w);
    }

    vector<long long> answer(M, mstCost);

    // 8. 각각의 도로를 제거했을 때 최소 비용 계산
    for (const auto& e : roads) {

        // 기존 MST에 없는 도로를 제거하면 영향 없음
        if (!used[e.id])
            continue;

        int child = edgeChild[e.id];

        int replacement = seg.query(pos[child]);

        if (replacement == INF) {

            // 두 트리를 다시 연결할 도로가 없음
            answer[e.id] = -1;

        } else {

            answer[e.id] =
                mstCost - e.w + replacement;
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