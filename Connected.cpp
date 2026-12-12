/*
[문제] 방향 그래프의 네트워크 통합

N개의 정점과 M개의 방향 간선으로 구성된 그래프가 있다.

두 정점 u, v에 대해

u에서 v로 이동할 수 있고,
v에서도 u로 이동할 수 있다면

두 정점은 같은 강한 연결 요소(SCC)에 속한다.

다음 두 가지를 구하라.

1. 그래프에 존재하는 강한 연결 요소의 개수
2. 전체 그래프를 하나의 강한 연결 요소로 만들기 위해
   추가해야 하는 최소 방향 간선 개수

서로 다른 두 정점 사이에 임의의 방향 간선을
추가할 수 있다.

[입력]
N M
M개의 줄에 u v

u에서 v로 향하는 방향 간선을 의미한다.

[제한 조건]
1 <= N <= 200,000
0 <= M <= 500,000

[예제 입력]
6 7
1 2
2 1
2 3
3 4
4 3
4 5
5 6

[예제 출력]
4
1

[예제 설명]
SCC 1 : {1, 2}
SCC 2 : {3, 4}
SCC 3 : {5}
SCC 4 : {6}

6 -> 1 간선을 추가하면 모든 정점이
서로 도달할 수 있게 된다.

[시간복잡도]
O(N + M)

[공간복잡도]
O(N + M)

[알고리즘]
Kosaraju Algorithm

1. 원본 그래프에서 DFS를 수행하며 종료 순서를 기록한다.
2. 역방향 그래프에서 종료 순서의 역순으로 DFS를 수행한다.
3. 각 DFS에서 탐색한 정점들을 하나의 SCC로 묶는다.
4. SCC를 정점으로 하는 DAG를 구성한다.

정점 수가 많으므로 재귀 대신 명시적인 stack을 사용한다.
*/

#include <bits/stdc++.h>
using namespace std;

int N, M;

vector<vector<int>> graph;
vector<vector<int>> reverseGraph;

vector<bool> visited;
vector<int> order;
vector<int> component;

// 각 정점에서 다음에 검사할 인접 정점의 인덱스
vector<int> nextEdge;

// 첫 번째 DFS: 정점의 탐색 종료 순서 기록
void dfs1(int start) {
    stack<int> st;

    st.push(start);
    visited[start] = true;

    while (!st.empty()) {
        int cur = st.top();

        // 아직 검사하지 않은 인접 정점이 존재하는 경우
        if (nextEdge[cur] < (int)graph[cur].size()) {

            int next = graph[cur][nextEdge[cur]];

            nextEdge[cur]++;

            if (!visited[next]) {
                visited[next] = true;
                st.push(next);
            }
        }
        else {
            // 모든 인접 정점의 검사가 끝난 경우
            // 재귀 DFS에서 함수가 종료되는 시점과 동일하다.
            order.push_back(cur);

            st.pop();
        }
    }
}

// 두 번째 DFS: 역방향 그래프에서 SCC 번호 부여
void dfs2(int start, int id) {
    stack<int> st;

    st.push(start);
    component[start] = id;

    while (!st.empty()) {
        int cur = st.top();
        st.pop();

        for (int next : reverseGraph[cur]) {
            if (component[next] != -1)
                continue;

            component[next] = id;
            st.push(next);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;

    graph.resize(N + 1);
    reverseGraph.resize(N + 1);

    visited.assign(N + 1, false);
    component.assign(N + 1, -1);
    nextEdge.assign(N + 1, 0);

    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;

        graph[u].push_back(v);

        // 간선의 방향을 반대로 저장
        reverseGraph[v].push_back(u);
    }

    // 첫 번째 DFS
    for (int i = 1; i <= N; i++) {
        if (!visited[i])
            dfs1(i);
    }

    // 종료 순서의 역순
    reverse(order.begin(), order.end());

    int sccCount = 0;

    // 두 번째 DFS
    for (int x : order) {
        if (component[x] == -1) {
            dfs2(x, sccCount);
            sccCount++;
        }
    }

    cout << sccCount << '\n';

    // 이미 하나의 SCC라면 추가 간선이 필요하지 않다.
    if (sccCount == 1) {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> indegree(sccCount, 0);
    vector<int> outdegree(sccCount, 0);

    // SCC 사이의 간선을 조사
    for (int u = 1; u <= N; u++) {
        for (int v : graph[u]) {

            int cu = component[u];
            int cv = component[v];

            // 같은 SCC 내부의 간선은 무시
            if (cu == cv)
                continue;

            outdegree[cu]++;
            indegree[cv]++;
        }
    }

    int sources = 0;
    int sinks = 0;

    for (int i = 0; i < sccCount; i++) {

        // 외부에서 들어오는 간선이 없는 SCC
        if (indegree[i] == 0)
            sources++;

        // 외부로 나가는 간선이 없는 SCC
        if (outdegree[i] == 0)
            sinks++;
    }

    // 모든 SCC를 하나의 SCC로 연결하기 위한
    // 최소 추가 간선 개수
    cout << max(sources, sinks) << '\n';

    return 0;
}