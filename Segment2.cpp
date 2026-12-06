/*
[문제] 동적 수열의 최대 연속 부분 수열과 개수

[알고리즘] Segment Tree + Lazy Propagation
[예상 난이도] 플래티넘 상위권 ~ 다이아몬드 하위권

길이가 N인 정수 수열 A가 주어진다.

다음 세 종류의 쿼리를 순서대로 처리하시오.

1 i x
    A[i]의 값을 x로 변경한다.

2 l r
    l <= i <= r인 모든 i에 대해
    A[i] = -A[i]로 변경한다.
    즉, 해당 구간에 속하는 모든 원소의 부호를 반전시킨다.

3 l r
    A[l]부터 A[r]까지의 구간에서 선택할 수 있는
    연속 부분 수열의 합 중 최댓값과
    그 최댓값을 갖는 연속 부분 수열의 개수를 출력한다.

부분 수열의 시작 인덱스 또는 종료 인덱스가 다르면
서로 다른 부분 수열로 간주한다.

빈 부분 수열은 허용하지 않는다.
모든 인덱스는 1부터 시작한다.


[입력]

첫째 줄에 수열의 길이 N과 쿼리의 개수 Q가 주어진다.

둘째 줄에 N개의 정수 A[1], A[2], ..., A[N]이 주어진다.

셋째 줄부터 Q개의 쿼리가 주어진다.


[출력]

3번 쿼리가 주어질 때마다 최대 연속 부분 수열의 합과
그 합을 갖는 부분 수열의 개수를 공백으로 구분하여 출력한다.

개수에 대해 모듈러 연산을 수행하지 않는다.


[제한 조건]

1 <= N, Q <= 200,000
-10^9 <= A[i], x <= 10^9
1 <= i <= N
1 <= l <= r <= N

시간 제한: 3초 (가정)
메모리 제한: 256MB (가정)


[입력 예제]

5 9
1 -1 1 -1 1
3 1 5
2 2 4
3 1 5
3 2 4
1 3 0
3 1 5
2 1 5
3 1 5
3 2 3


[출력 예제]

1 6
3 1
1 3
4 1
0 1
0 1


[예제 설명]

초기 수열
[1, -1, 1, -1, 1]

3 1 5
    최대 합: 1
    해당 부분 수열: 6개

2 2 4
    [1, 1, -1, 1, 1]

3 1 5
    최대 합: 3
    해당 부분 수열: 1개

3 2 4
    최대 합: 1
    해당 부분 수열: 3개
    인덱스 범위: [2, 2], [2, 4], [4, 4]

1 3 0
    [1, 1, 0, 1, 1]

3 1 5
    최대 합: 4
    해당 부분 수열: 1개

2 1 5
    [-1, -1, 0, -1, -1]

3 1 5
    최대 합: 0
    해당 부분 수열: 1개

3 2 3
    최대 합: 0
    해당 부분 수열: 1개


[목표 시간복잡도]

트리 구성: O(N)
1번 쿼리: O(log N)
2번 쿼리: O(log N)
3번 쿼리: O(log N)

전체 시간복잡도: O(N + Q log N)
공간복잡도: O(N)
*/

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 부분 수열의 합과 해당 합의 등장 횟수
struct Best {
    ll val;
    ll cnt;
};

// 최댓값 또는 최솟값 관련 정보
struct Info {
    Best pref;
    Best suff;
    Best sub;
};

// 세그먼트 트리 노드
struct Node {
    ll sum;

    Info hi;  // 최대 prefix, suffix, subarray
    Info lo;  // 최소 prefix, suffix, subarray

    bool lazyFlip;
};

vector<ll> arr;
vector<Node> tree;

// 두 후보 중 더 좋은 값을 선택
// 값이 같으면 등장 횟수를 합산
Best choose(Best a, Best b, bool isMax) {
    if (a.val == b.val)
        return {a.val, a.cnt + b.cnt};

    if (isMax)
        return (a.val > b.val) ? a : b;

    return (a.val < b.val) ? a : b;
}

// 리프 노드 생성
Node makeNode(ll x) {
    Node p;

    p.sum = x;

    p.hi.pref = {x, 1};
    p.hi.suff = {x, 1};
    p.hi.sub = {x, 1};

    p.lo.pref = {x, 1};
    p.lo.suff = {x, 1};
    p.lo.sub = {x, 1};

    p.lazyFlip = false;

    return p;
}

// 두 구간의 최대 또는 최소 부분 수열 정보 병합
Info mergeInfo(const Info &L, const Info &R,
               ll leftSum, ll rightSum, bool isMax) {

    Info res;

    // Prefix
    res.pref = choose(
        L.pref,
        {leftSum + R.pref.val, R.pref.cnt},
        isMax
    );

    // Suffix
    res.suff = choose(
        R.suff,
        {rightSum + L.suff.val, L.suff.cnt},
        isMax
    );

    // 왼쪽과 오른쪽 구간에 걸쳐 있는 부분 수열
    Best cross = {
        L.suff.val + R.pref.val,
        L.suff.cnt * R.pref.cnt
    };

    // Subarray
    res.sub = choose(
        choose(L.sub, R.sub, isMax),
        cross,
        isMax
    );

    return res;
}

// 두 자식 노드 병합
Node merge(const Node &L, const Node &R) {
    Node res;

    res.sum = L.sum + R.sum;

    res.hi = mergeInfo(
        L.hi, R.hi,
        L.sum, R.sum,
        true
    );

    res.lo = mergeInfo(
        L.lo, R.lo,
        L.sum, R.sum,
        false
    );

    res.lazyFlip = false;

    return res;
}

// 세그먼트 트리 구성
void build(int node, int start, int end) {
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

// 현재 노드가 담당하는 구간의 부호 반전
void applyFlip(int node) {
    Node &p = tree[node];

    p.sum = -p.sum;

    // 기존 최댓값은 새로운 최솟값이 되고
    // 기존 최솟값은 새로운 최댓값이 된다.
    swap(p.hi, p.lo);

    p.hi.pref.val = -p.hi.pref.val;
    p.hi.suff.val = -p.hi.suff.val;
    p.hi.sub.val = -p.hi.sub.val;

    p.lo.pref.val = -p.lo.pref.val;
    p.lo.suff.val = -p.lo.suff.val;
    p.lo.sub.val = -p.lo.sub.val;

    // 두 번 반전시키면 원래 상태로 돌아온다.
    p.lazyFlip = !p.lazyFlip;
}

// 지연된 부호 반전을 자식 노드에 전달
void push(int node, int start, int end) {
    if (start == end || !tree[node].lazyFlip)
        return;

    applyFlip(node * 2);
    applyFlip(node * 2 + 1);

    tree[node].lazyFlip = false;
}

// 1번 쿼리: 특정 원소의 값 변경
void update(int node, int start, int end,
            int idx, ll value) {

    if (start == end) {
        tree[node] = makeNode(value);
        return;
    }

    push(node, start, end);

    int mid = (start + end) / 2;

    if (idx <= mid)
        update(node * 2, start, mid, idx, value);
    else
        update(node * 2 + 1, mid + 1, end, idx, value);

    tree[node] = merge(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// 2번 쿼리: 구간 부호 반전
void rangeFlip(int node, int start, int end,
               int l, int r) {

    // 현재 구간과 변경 대상 구간이 겹치지 않음
    if (end < l || r < start)
        return;

    // 현재 구간이 변경 대상 구간에 완전히 포함됨
    if (l <= start && end <= r) {
        applyFlip(node);
        return;
    }

    push(node, start, end);

    int mid = (start + end) / 2;

    rangeFlip(node * 2, start, mid, l, r);
    rangeFlip(node * 2 + 1, mid + 1, end, l, r);

    tree[node] = merge(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// 3번 쿼리: 구간 정보 반환
Node query(int node, int start, int end,
           int l, int r) {

    if (l <= start && end <= r)
        return tree[node];

    push(node, start, end);

    int mid = (start + end) / 2;

    // 왼쪽 자식에만 쿼리 구간이 존재
    if (r <= mid)
        return query(node * 2, start, mid, l, r);

    // 오른쪽 자식에만 쿼리 구간이 존재
    if (l > mid)
        return query(node * 2 + 1, mid + 1, end, l, r);

    // 양쪽 자식에 걸쳐 쿼리 구간이 존재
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

    int N, Q;
    cin >> N >> Q;

    arr.resize(N + 1);
    tree.resize(4 * N + 4);

    for (int i = 1; i <= N; i++)
        cin >> arr[i];

    build(1, 1, N);

    while (Q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int i;
            ll x;

            cin >> i >> x;

            update(1, 1, N, i, x);
        }
        else if (type == 2) {
            int l, r;

            cin >> l >> r;

            rangeFlip(1, 1, N, l, r);
        }
        else if (type == 3) {
            int l, r;

            cin >> l >> r;

            Node res = query(1, 1, N, l, r);

            cout << res.hi.sub.val << ' '
                 << res.hi.sub.cnt << '\n';
        }
    }

    return 0;
}