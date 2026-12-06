/*
문제 설명

정수 N개로 이루어진 배열 A가 주어진다.
이후 Q개의 연산을 수행한다.

K는 부분배열에서 삭제할 수 있는 원소의 최대 개수이다.

연산은 두 종류로 구성된다.

- 1 m i1 x1 i2 x2 ... im xm
  배열의 m개 원소를 변경한다.
  배열의 i1번째 원소를 x1으로,
  i2번째 원소를 x2로, ...,
  im번째 원소를 xm으로 변경한다.
  동일한 인덱스가 여러 번 등장하면 입력 순서대로 변경한다.

- 2 l r k
  배열의 [l, r] 구간에서 연속 부분배열을 하나 선택하고,
  그 부분배열에서 최대 k개의 원소를 삭제하여
  얻을 수 있는 최대합을 출력한다.

원소를 삭제하지 않아도 되며, 공집합을 선택할 수도 있다.
공집합의 합은 0이다.

단, 원소를 삭제하기 전의 부분배열은 반드시 연속되어 있어야 한다.

입력 형식
첫째 줄에 N, Q, K가 주어진다.
둘째 줄에 배열 A의 N개 원소가 주어진다.
이후 Q개의 줄에 각각의 연산이 주어진다.

제한 조건
1 <= N <= 50,000
1 <= Q <= 100,000
0 <= K <= 10
0 <= k <= K
1 <= l <= r <= N
1 <= i <= N
1 <= m <= N
-10^9 <= A[i], x <= 10^9
모든 변경 연산에서 m의 총합은 100,000 이하이다.

입력 예시
6 5 2
5 -4 3 -7 6 2
2 1 6 0
2 1 6 1
2 1 6 2
1 2 2 4 4 7
2 1 6 2

출력 예시
8
11
16
27

시간복잡도
트리 구성: O(N(K+1)^2)
노드 병합: O((K+1)^2)
원소 하나 변경: O((K+1)^2 log N)
원소 m개 변경: O(m(K+1)^2 log N)
구간 질의: O((K+1)^2 log N)

공간복잡도: O(N(MAX_K+1))
*/

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

using ll = long long;

const int MAX_K = 10;

int K;

struct Node {
    ll sum[MAX_K + 1];
    ll pref[MAX_K + 1];
    ll suff[MAX_K + 1];
    ll best[MAX_K + 1];
};

vector<ll> arr;
vector<Node> tree;

// 리프 노드 생성
Node makeNode(ll x) {
    Node res{};

    // 원소 삭제를 허용하지 않는 경우
    res.sum[0] = x;
    res.pref[0] = max(0LL, x);
    res.suff[0] = max(0LL, x);
    res.best[0] = max(0LL, x);

    // 최대 k개의 원소 삭제를 허용하는 경우
    for (int k = 1; k <= K; ++k) {
        res.sum[k] = max(0LL, x);
        res.pref[k] = max(0LL, x);
        res.suff[k] = max(0LL, x);
        res.best[k] = max(0LL, x);
    }

    return res;
}

// 두 구간 병합
Node merge(const Node& L, const Node& R) {
    Node res{};

    // k: 현재 허용되는 최대 삭제 개수
    for (int k = 0; k <= K; ++k) {

        // 초기값 설정
        res.sum[k] = L.sum[0] + R.sum[k];

        res.pref[k] = L.pref[k];

        res.suff[k] = R.suff[k];

        res.best[k] = max(
            L.best[k],
            R.best[k]
        );

        // i: 왼쪽 구간에 허용되는 최대 삭제 개수
        // j: 오른쪽 구간에 허용되는 최대 삭제 개수
        // i + j = k

        for (int i = 0; i <= k; ++i) {
            int j = k - i;

            // 1. 전체 구간의 최대합
            res.sum[k] = max(
                res.sum[k],
                L.sum[i] + R.sum[j]
            );

            // 2. 최대 Prefix
            res.pref[k] = max(
                res.pref[k],
                L.sum[i] + R.pref[j]
            );

            // 3. 최대 Suffix
            res.suff[k] = max(
                res.suff[k],
                L.suff[i] + R.sum[j]
            );

            // 4. 최대 부분배열 합
            res.best[k] = max(
                res.best[k],
                L.suff[i] + R.pref[j]
            );
        }
    }

    return res;
}

// Segment Tree 초기 구성
void build(int node, int start, int end) {

    // 리프 노드에 도달한 경우
    if (start == end) {
        tree[node] = makeNode(arr[start]);
        return;
    }

    int mid = (start + end) / 2;

    // 왼쪽 자식 구성
    build(node * 2, start, mid);

    // 오른쪽 자식 구성
    build(node * 2 + 1, mid + 1, end);

    // 두 자식 노드를 병합하여 부모 노드 구성
    tree[node] = merge(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// 특정 원소 변경
void update(int node, int start, int end,
            int idx, ll value) {

    // 변경 대상인 리프 노드에 도달
    if (start == end) {
        arr[idx] = value;
        tree[node] = makeNode(value);
        return;
    }

    int mid = (start + end) / 2;

    // 변경 대상이 왼쪽 구간에 존재
    if (idx <= mid) {
        update(
            node * 2, start, mid,
            idx, value
        );
    }

    // 변경 대상이 오른쪽 구간에 존재
    else {
        update(
            node * 2 + 1, mid + 1, end,
            idx, value
        );
    }

    // 변경된 자식 노드의 정보를 부모 노드에 반영
    tree[node] = merge(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// 구간 질의
Node query(int node, int start, int end,
           int l, int r) {

    // 현재 구간이 질의 구간에 완전히 포함
    if (l <= start && end <= r) {
        return tree[node];
    }

    int mid = (start + end) / 2;

    // 왼쪽 자식만 탐색
    if (r <= mid) {
        return query(
            node * 2, start, mid, l, r
        );
    }

    // 오른쪽 자식만 탐색
    if (l > mid) {
        return query(
            node * 2 + 1, mid + 1, end, l, r
        );
    }

    // 양쪽 자식 탐색
    Node L = query(
        node * 2, start, mid, l, r
    );

    Node R = query(
        node * 2 + 1, mid + 1, end, l, r
    );

    // 질의 구간에 해당하는 임시 노드 반환
    return merge(L, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;

    cin >> n >> q >> K;

    arr.resize(n + 1);
    tree.resize(4 * n + 4);

    // 초기 배열 입력
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }

    // Segment Tree 초기 구성
    build(1, 1, n);

    while (q--) {
        int type;
        cin >> type;

        // 1번 연산: 여러 원소 변경
        if (type == 1) {
            int m;
            cin >> m;

            // 하나의 연산에서 m번 update 수행
            for (int t = 0; t < m; ++t) {
                int idx;
                ll value;

                cin >> idx >> value;

                update(1, 1, n, idx, value);
            }
        }

        // 2번 연산: 최대 k개 삭제를 허용하는 구간 질의
        else if (type == 2) {
            int l, r, k;

            cin >> l >> r >> k;

            Node result = query(1, 1, n, l, r);

            cout << result.best[k] << '\n';
        }
    }

    return 0;
}