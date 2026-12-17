/*
[문제] 구간 합의 최댓값 최소화

N개의 정수로 이루어진 배열 A가 주어진다.
배열에는 양수, 음수, 0이 모두 포함될 수 있다.

배열을 최대 K개의 비어 있지 않은 연속 구간으로 분할하려고 한다.

모든 원소는 반드시 하나의 구간에 포함되어야 하며,
각 구간은 서로 겹칠 수 없다.

각 구간의 원소 합을 구한 뒤, 그중 최댓값을 M이라고 하자.

가능한 모든 분할 방법 중 M의 최솟값을 구하여라.


[입력]

첫 번째 줄에 정수 N과 K가 주어진다.
두 번째 줄에 N개의 정수 A[1], A[2], ..., A[N]이 주어진다.


[제약 조건]

1 <= K <= N <= 100,000
-1,000,000,000 <= A[i] <= 1,000,000,000


[입력 예시]

6 3
7 -5 6 -2 4 -3


[출력 예시]

4


[예시 설명]

다음과 같이 배열을 3개의 구간으로 분할할 수 있다.

[7, -5] / [6, -2] / [4, -3]

첫 번째 구간의 합: 2
두 번째 구간의 합: 4
세 번째 구간의 합: 1

구간 합의 최댓값은 max(2, 4, 1) = 4이다.

어떻게 분할하더라도 구간 합의 최댓값을
4보다 작게 만들 수 없으므로 정답은 4이다.


[주의 사항]

배열에 음수가 포함되므로 현재 구간의 합이
특정 값을 초과했다고 해서 즉시 구간을 분할하는
Greedy Algorithm은 올바른 결과를 보장하지 않는다.

목표 시간복잡도: O(N log N log S)
단, S는 모든 원소의 절댓값의 합 + 2이다.
*/

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int INF = 1e9;

int N, K;
vector<ll> A, prefix, coord;
vector<int> tree, pos;
int M;

// 펜윅 트리 갱신
void update(int idx, int val) {
    while (idx <= M) {//M: 펜윅트리 전체 원소 개수
        tree[idx] = min(tree[idx], val);
        idx += idx & -idx;
    }//idx&-idx는 구간 크기를 나타냄. 
    //그리고 펜윅트리는 인덱스의 LSB가 해당 노드의 크기를 의미
}//펜윅트리의 노드 개수는 원본 배열의 원소 개수와 동일.
//특정 인덱스의 값을 수정하면 해당 구간 포함하는 더 큰 구간들도 수정해야하니 idx를 증가


// 1번부터 idx번까지의 최솟값 반환
int query(int idx) {
    int ret = INF;

    while (idx > 0) {
        ret = min(ret, tree[idx]);
        idx -= idx & -idx;
    }

    return ret;
}
//펜윅 트리에 저장하는 값은 현재 위치까지 분할하는 데 필요한 최소 구간 개수
// 각 구간의 합을 limit 이하로 제한하면서
// 최대 K개의 구간으로 분할할 수 있는지 검사
bool check(ll limit) {
    fill(tree.begin(), tree.end(), INF);

    //pos[0]은 누적합 0에 대응됨. 필요한 구간 개수는 당연히 0개
    update(pos[0], 0);

    int dp = INF;
/*dp[i]: A[1]부터 A[i]까지 각 구간의 합이 
limit 이하가 되도록 분할할 때 필요한 최소 구간 개수.
tree에는 구간 개수(dp값)가 노드값으로 들어감. 
*/
    for (int i = 1; i <= N; i++) {

        ll target = prefix[i] - limit;

        int idx = lower_bound(
            coord.begin(), coord.end(), target
        ) - coord.begin();

        // prefix[j] >= prefix[i] - limit을
        // 만족하는 j들의 dp[j] 중 최솟값
    //식은 어디에서 구간을 나눌 수 있는지를 판단하는 조건
        int best = query(M - idx);
/*main에서 pos를 원래 coord의 역순으로 배치했기에 
check의 query에서도 M-idx로 역순 기준으로 찾는 것
*/
        if (best == INF) {
            dp = INF;
        }
        else {
            dp = best + 1;
            update(pos[i], dp);
        }
    }

    return dp <= K;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> K;

    A.resize(N + 1);
    prefix.resize(N + 1, 0);
    pos.resize(N + 1);//트리의 인덱스 저장

    ll sumAbs = 0;

    for (int i = 1; i <= N; i++) {
        cin >> A[i];

        prefix[i] = prefix[i - 1] + A[i];
        sumAbs += abs(A[i]);
    }

    // 누적 합 좌표 압축
    coord = prefix;

    sort(coord.begin(), coord.end());

    coord.erase(
        unique(coord.begin(), coord.end()),
        coord.end()
    );

    M = coord.size();

    tree.resize(M + 1, INF);

    // 좌표를 역순으로 부여
//prefix[i]를 펜윅 트리에서 사용할 인덱스로 변환하는 과정
    for (int i = 0; i <= N; i++) {
        int idx = lower_bound(
            coord.begin(), coord.end(), prefix[i]
        ) - coord.begin();

        pos[i] = M - idx;
    }

    // 정답의 탐색 범위
    ll l = -sumAbs;
    ll r = sumAbs;

    // Parametric Search
    while (l < r) {
        ll mid = l + (r - l) / 2;

        if (check(mid)) {
            r = mid;
        }
        else {
            l = mid + 1;
        }
    }

    cout << l << '\n';

    return 0;
}
