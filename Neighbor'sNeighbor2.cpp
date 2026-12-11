/*
[문제: Weighted Tree Path Counting]

N개의 정점과 N-1개의 간선으로 이루어진 무방향 트리가 주어진다.
각 간선에는 양수, 음수 또는 0의 가중치가 부여되어 있다.

서로 다른 두 정점 u, v 사이의 유일한 단순 경로에 포함된
모든 간선의 가중치 합을 S(u, v)라고 정의한다.

다음 조건을 만족하는 서로 다른 정점 쌍 (u, v)의 개수를 구하여라.

    L <= S(u, v) <= R

단, (u, v)와 (v, u)는 동일한 정점 쌍으로 간주한다.


[입력]

첫 번째 줄에 정점의 개수 N과 두 정수 L, R이 주어진다.

이후 N-1개의 줄에 세 정수 u, v, w가 주어진다.
이는 정점 u와 v를 연결하는 간선의 가중치가 w임을 의미한다.


[입력 제한]

2 <= N <= 200,000
-10^14 <= L <= R <= 10^14
1 <= u, v <= N
-10^9 <= w <= 10^9

주어진 그래프는 항상 트리이다.


[출력]

조건을 만족하는 서로 다른 정점 쌍의 개수를 출력한다.


[입력 예시]

5 -3 3
1 2 -4
1 3 7
3 4 -5
3 5 2


[출력 예시]

5
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int N;
ll L, R;
ll ans = 0;

vector<vector<pair<int, ll>>> adj;
vector<int> sz, parent;
vector<bool> removed;

ll countPairs(const vector<ll>& dist, ll limit){
    int l = 0;
    int r = (int)dist.size() - 1;

    ll cnt = 0;

    while(l < r){
        if(dist[l] + dist[r] <= limit){
            cnt += r - l;
            l++;
        }
        else{
            r--;
        }
    }

    return cnt;
}

ll countRange(vector<ll>& dist){
    sort(dist.begin(), dist.end());

    return countPairs(dist, R) - countPairs(dist, L - 1);
}

int findCentroid(int start){
    vector<int> nodes;
    stack<int> st;

    st.push(start);
    parent[start] = 0;

    while(!st.empty()){
        int u = st.top();
        st.pop();

        nodes.push_back(u);
        sz[u] = 1;

        for(auto [v, w] : adj[u]){
            if(removed[v] || v == parent[u])
                continue;

            parent[v] = u;
            st.push(v);
        }
    }

    for(int i = (int)nodes.size() - 1; i >= 0; i--){
        int u = nodes[i];

        if(parent[u] != 0)
            sz[parent[u]] += sz[u];
    }

    int total = nodes.size();

    for(int u : nodes){
        int largest = total - sz[u];

        for(auto [v, w] : adj[u]){
            if(removed[v] || v == parent[u])
                continue;

            largest = max(largest, sz[v]);
        }

        if(largest <= total / 2)
            return u;
    }

    return start;
}

vector<ll> collectDistances(int start, int p, ll weight){
    vector<ll> dist;
    stack<tuple<int, int, ll>> st;

    st.push({start, p, weight});

    while(!st.empty()){
        auto [u, par, d] = st.top();
        st.pop();

        dist.push_back(d);

        for(auto [v, w] : adj[u]){
            if(removed[v] || v == par)
                continue;

            st.push({v, u, d + w});
        }
    }

    return dist;
}

void decompose(int start){
    int centroid = findCentroid(start);

    removed[centroid] = true;

    vector<ll> allDist = {0};

    for(auto [v, w] : adj[centroid]){
        if(removed[v])
            continue;

        vector<ll> dist = collectDistances(v, centroid, w);

        ans -= countRange(dist);

        for(ll d : dist)
            allDist.push_back(d);
    }

    ans += countRange(allDist);

    for(auto [v, w] : adj[centroid]){
        if(!removed[v])
            decompose(v);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> L >> R;

    adj.resize(N + 1);
    sz.resize(N + 1);
    parent.resize(N + 1);
    removed.resize(N + 1, false);

    for(int i = 0; i < N - 1; i++){
        int u, v;
        ll w;

        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    decompose(1);

    cout << ans << '\n';

    return 0;
}