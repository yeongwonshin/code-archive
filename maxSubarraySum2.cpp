/*
문제 설명
정수 N개로 이루어진 배열 A가 주어진다. 이후 Q개의 연산을 수행한다.

연산은 두 종류로 구성된다.
- 1 i x : 배열의 i번째 원소를 x로 변경한다.
- 2 l r : 배열의 [l,r] 구간에서 연속 부분배열을 하나 선택하고, 그 부분배열에서 최대 한 개의 원소를 삭제하여 얻을 수 있는 최대합을 출력한다.
원소를 삭제하지 않아도 되며, 공집합을 선택할 수도 있다. 공집합의 합은 0이다.

단, 원소를 삭제하기 전의 부분배열은 반드시 연속되어 있어야 한다.
*/

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

using ll = long long;

struct Node {
    ll sum0, sum1;
    ll pref0, pref1;
    ll suff0, suff1;
    ll best0, best1;
};

vector<ll> arr;
vector<Node> tree;

// 리프 노드 생성
Node makeNode(ll x) {
    ll v = max(0LL, x);

    return {
        x, v,       // sum0, sum1
        v, v,       // pref0, pref1
        v, v,       // suff0, suff1
        v, v        // best0, best1
    };
}

// 두 자식 노드 병합
Node merge(const Node& L, const Node& R) {
    Node res;

    // 1. 전체 구간의 합
    res.sum0 = L.sum0 + R.sum0;

    res.sum1 = max(
        L.sum1 + R.sum0,
        L.sum0 + R.sum1
    );

    // 2. 최대 Prefix
    res.pref0 = max(
        L.pref0,
        L.sum0 + R.pref0
    );

    res.pref1 = max({
        L.pref1,
        L.sum1 + R.pref0,
        L.sum0 + R.pref1
    });

    // 3. 최대 Suffix
    res.suff0 = max(
        R.suff0,
        R.sum0 + L.suff0
    );

    res.suff1 = max({
        R.suff1,
        R.sum1 + L.suff0,
        R.sum0 + L.suff1
    });

    // 4. 삭제 없는 최대 부분배열 합
    res.best0 = max({
        L.best0,
        R.best0,
        L.suff0 + R.pref0
    });

    // 5. 최대 한 개 삭제한 최대 부분배열 합
    res.best1 = max({
        L.best1,
        R.best1,
        L.suff1 + R.pref0,
        L.suff0 + R.pref1
    });

    return res;
}

// Segment Tree 초기 구성
void build(int node, int start, int end) {
//node: 노드 번호, start, end: 해당 노드가 담당하는 시작 및 끝 인덱스
    if (start == end) {
        tree[node] = makeNode(arr[start]);
        return;
    }

    int mid = (start + end) / 2;

    build(node * 2, start, mid);
    build(node * 2 + 1, mid + 1, end);

    tree[node] = merge(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// 특정 원소 변경
void update(int node, int start, int end,
            int idx, ll value) {
//idx: 변경하려는 원본 배열의 인덱스
    if (start == end) {//리프 노드에 도달했는지 여부 체크
        arr[idx] = value;
        tree[node] = makeNode(value);
        return;
    }

    int mid = (start + end) / 2;

    if (idx <= mid) {
        update(node * 2, start, mid,
               idx, value);
    } else {
        update(node * 2 + 1, mid + 1, end,
               idx, value);
    }

    tree[node] = merge(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// 구간 질의
Node query(int node, int start, int end,
           int l, int r) {
//node:현재 탐색 중인 노드 번호
    // 현재 구간이 탐색 구간에 완전히 포함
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

    // 양쪽 자식 탐색 후 병합
    Node L = query(
        node * 2, start, mid, l, r
    );

    Node R = query(
        node * 2 + 1, mid + 1, end, l, r
    );

    return merge(L, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    arr.resize(n + 1);
    tree.resize(4 * n + 4);

    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }

    build(1, 1, n);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int i;
            ll x;

            cin >> i >> x;

            update(1, 1, n, i, x);
        } else {
            int l, r;
            cin >> l >> r;

            Node result = query(1, 1, n, l, r);

            cout << result.best1 << '\n';
        }
    }

    return 0;
}