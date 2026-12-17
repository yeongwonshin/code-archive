#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int MAXN = 100005;

struct Edge {
    int to;
    ll w;
};

int N, K;
vector<Edge> adj[MAXN];

ll subSize[MAXN];      // 서브트리 크기
ll subDist[MAXN];      // u -> 서브트리 노드 거리합
ll subPair[MAXN];      // 서브트리 내부 쌍 거리합

ll upDist[MAXN];       // u -> 부모쪽(서브트리 외부) 거리합
ll upPair[MAXN];       // 외부 컴포넌트 내부 쌍 거리합

ll totalPair;          // 전체 트리 쌍 거리합
ll answer = LLONG_MAX;

void dfsSub(int u, int p) {
    subSize[u] = 1;
    subDist[u] = 0;
    subPair[u] = 0;

    for (auto &e : adj[u]) {
        int v = e.to;
        ll w = e.w;
        if (v == p) continue;

        dfsSub(v, u);

        // u 기준으로 v 서브트리까지 거리합
        ll distToVsub = subDist[v] + w * subSize[v];

        // 새로 생기는 쌍 거리합
        subPair[u] += subPair[v];
        subPair[u] += distToVsub * subSize[u];
        subPair[u] += subDist[u] * subSize[v];

        subDist[u] += distToVsub;
        subSize[u] += subSize[v];
    }
}

void dfsUp(int u, int p) {
    answer = min(answer, max(subPair[u], upPair[u]));

    for (auto &e : adj[u]) {
        int v = e.to;
        ll w = e.w;
        if (v == p) continue;

        ll s = subSize[v];          
        ll outside = N - s;         

        ll distFromUtoOutside =
            upDist[u] + (subDist[u] - (subDist[v] + w * s));

        upDist[v] = distFromUtoOutside + w * outside;

        ll cross =
            subDist[v] * outside
            + distFromUtoOutside * s
            + w * s * outside;

        upPair[v] = totalPair - subPair[v] - cross;

        dfsUp(v, u);
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> K;

    for (int i = 1; i < N; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    dfsSub(1, 0);

    if (K == 1) {
        cout << subPair[1] << "\n";
        return 0;
    }

    totalPair = subPair[1];

    upDist[1] = 0;
    upPair[1] = 0;

    dfsUp(1, 0);

    cout << answer << "\n";
}
