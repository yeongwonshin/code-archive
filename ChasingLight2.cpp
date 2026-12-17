/*chasingLight.cpp와 문제는 동일하나 같은 시간복잡도의 
dfs로 구현
*/
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Light {
    ll x, y, s, e;
};

int N;
vector<Light> lights;
vector<ll> memo;

ll dist(const Light& a, const Light& b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

ll dfs(int i) {
    // 이미 계산한 결과가 있으면 재사용
    ll &best = memo[i];//memo에 크기 할당치 않고, 전역에 선언만 했어도 괜찮.
    if(best!=-1)return best;
    best =0;
    for (int j = i + 1; j < N; j++) {
        ll arrival = lights[i].e + dist(lights[i], lights[j]);

        if (arrival > lights[j].e) continue;

        ll start = max(arrival, lights[j].s);
        ll gain = lights[j].e - start;

        best = max(best, gain + dfs(j));
    }

    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    lights.resize(N);
    memo.assign(N, -1);

    for (int i = 0; i < N; i++) {
        cin >> lights[i].x >> lights[i].y
            >> lights[i].s >> lights[i].e;
    }

    sort(lights.begin(), lights.end(),
         [](const Light& a, const Light& b) {
             return a.e < b.e;
         });

    ll ans = 0;

    for (int i = 0; i < N; i++) {
        ll arrival = abs(lights[i].x) + abs(lights[i].y);

        if (arrival > lights[i].e) continue;

        ll start = max(arrival, lights[i].s);
        ll gain = lights[i].e - start;

        ans = max(ans, gain + dfs(i));
    }

    cout << ans << '\n';

    return 0;
}