#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int findRoot(int x, vector<int>& parent){
    if(parent[x]==x)return x;
    return parent[x]=findRoot(parent[x], parent);
}
bool unite(int a, int b, vector<int>&parent, vector<int>&sz){
    a = findRoot(a, parent);
    b = findRoot(b, parent);
    if(a==b) return false;
    if (sz[a]<sz[b])swap(a, b);
    parent[b]=a;
    sz[a]+=sz[b];
    return true;
}
long long roadNetwork(int N, vector<vector<int>> &roads) {
    long long answer = 0;
    vector<int> parent(N+1);
    vector<int> sz(N+1, 1);

    // TODO: Implement the roadNetwork function
    for(int i=1;i<=N;i++)parent[i]=i;
    sort(roads.begin(), roads.end(), [](const vector<int>& a, const vector<int>&b){
        return a[2]<b[2];
    });
    int cnt = 0;
    for(const auto&road:roads){
        int u=road[0];
        int v= road[1];
        int w = road[2];
        if(unite(u, v, parent, sz)){
            answer+=w;
            cnt++;
        }
        if(cnt==N-1)return answer;
    }
        return -1;
}


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    vector<vector<int> > roads(M, vector<int>(3));
    for (int i = 0; i < M; i++) {
        cin >> roads[i][0] >> roads[i][1] >> roads[i][2];
    }

    long long ans = roadNetwork(N, roads);
    cout << ans << '\n';

    return 0;
}
