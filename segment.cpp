/*
[문제] 수열의 상한·하한 제어
[알고리즘] Segment Tree Beats
[예상 난이도] 다이아몬드 하위권

길이가 N인 정수 수열 A가 주어진다.
다음 네 가지 종류의 쿼리를 처리하시오.

1 l r x
    l <= i <= r인 모든 i에 대해
    A[i] = min(A[i], x)로 변경한다.

2 l r x
    l <= i <= r인 모든 i에 대해
    A[i] = max(A[i], x)로 변경한다.

3 l r x
    l <= i <= r인 모든 i에 대해
    A[i] = A[i] + x로 변경한다.

4 l r
    A[l]부터 A[r]까지의 원소의 합을 출력한다.


[입력]

첫째 줄에 수열의 길이 N과 쿼리의 개수 Q가 주어진다.
둘째 줄에 N개의 정수 A[1], A[2], ..., A[N]이 주어진다.
셋째 줄부터 Q개의 쿼리가 주어진다.


[출력]

4번 쿼리가 주어질 때마다 해당 구간의 합을 출력한다.


[제한 조건]

1 <= N, Q <= 200,000
-1,000,000 <= A[i], x <= 1,000,000
1 <= l <= r <= N

시간 제한: 5초
메모리 제한: 512MB


[입력 예제]

6 11
5 1 7 3 9 4
4 1 6
1 2 5 6
4 2 5
2 1 4 4
4 1 6
3 3 6 -3
4 3 6
1 1 6 3
4 1 6
2 4 6 2
4 1 6


[출력 예제]

29
16
29
8
14
16
*/

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

const ll INF = (1LL << 60);

struct Node {
    ll sum;

    ll max1, max2;
    ll min1, min2;

    int maxCount, minCount;

    ll lazyAdd;
};

vector<Node> tree;
vector<ll> A;

// 두 자식 노드의 정보 병합
void pull(int node) {
    Node &p = tree[node];
    Node &l = tree[node * 2];
    Node &r = tree[node * 2 + 1];

    p.sum = l.sum + r.sum;

    if (l.max1 == r.max1) {
        p.max1 = l.max1;
        p.max2 = max(l.max2, r.max2);
        p.maxCount = l.maxCount + r.maxCount;
    }
    else if (l.max1 > r.max1) {
        p.max1 = l.max1;
        p.max2 = max(l.max2, r.max1);
        p.maxCount = l.maxCount;
    }
    else {
        p.max1 = r.max1;
        p.max2 = max(l.max1, r.max2);
        p.maxCount = r.maxCount;
    }

    if (l.min1 == r.min1) {
        p.min1 = l.min1;
        p.min2 = min(l.min2, r.min2);
        p.minCount = l.minCount + r.minCount;
    }
    else if (l.min1 < r.min1) {
        p.min1 = l.min1;
        p.min2 = min(l.min2, r.min1);
        p.minCount = l.minCount;
    }
    else {
        p.min1 = r.min1;
        p.min2 = min(l.min1, r.min2);
        p.minCount = r.minCount;
    }
}

// 세그먼트 트리 초기 구성
void build(int node, int start, int end) {
    tree[node].lazyAdd = 0;

    if (start == end) {
        ll x = A[start];

        tree[node] = {
            x,
            x, -INF,
            x, INF,
            1, 1,
            0
        };

        return;
    }

    int mid = (start + end) / 2;

    build(node * 2, start, mid);
    build(node * 2 + 1, mid + 1, end);

    pull(node);
}

// 구간 덧셈 적용
void applyAdd(int node, int start, int end, ll x) {
    Node &p = tree[node];

    p.sum += x * (end - start + 1);

    p.max1 += x;
    p.min1 += x;

    if (p.max2 != -INF)
        p.max2 += x;

    if (p.min2 != INF)
        p.min2 += x;

    p.lazyAdd += x;
}

// 최댓값을 x로 제한
void applyChmin(int node, ll x) {
    Node &p = tree[node];

    if (p.max1 <= x)
        return;

    p.sum += (x - p.max1) * p.maxCount;

    if (p.min1 == p.max1)
        p.min1 = x;

    else if (p.min2 == p.max1)
        p.min2 = x;

    p.max1 = x;
}

// 최솟값을 x로 제한
void applyChmax(int node, ll x) {
    Node &p = tree[node];

    if (p.min1 >= x)
        return;

    p.sum += (x - p.min1) * p.minCount;

    if (p.max1 == p.min1)
        p.max1 = x;

    else if (p.max2 == p.min1)
        p.max2 = x;

    p.min1 = x;
}

// 지연된 갱신을 자식 노드에 전달
void push(int node, int start, int end) {
    if (start == end)
        return;

    int mid = (start + end) / 2;

    int left = node * 2;
    int right = node * 2 + 1;

    if (tree[node].lazyAdd != 0) {
        ll x = tree[node].lazyAdd;

        applyAdd(left, start, mid, x);
        applyAdd(right, mid + 1, end, x);

        tree[node].lazyAdd = 0;
    }

    if (tree[left].max1 > tree[node].max1)
        applyChmin(left, tree[node].max1);

    if (tree[right].max1 > tree[node].max1)
        applyChmin(right, tree[node].max1);

    if (tree[left].min1 < tree[node].min1)
        applyChmax(left, tree[node].min1);

    if (tree[right].min1 < tree[node].min1)
        applyChmax(right, tree[node].min1);
}

// 1번 쿼리
void rangeChmin(int node, int start, int end,
                int l, int r, ll x) {

    if (end < l || r < start || tree[node].max1 <= x)
        return;

    if (l <= start && end <= r && tree[node].max2 < x) {
        applyChmin(node, x);
        return;
    }

    push(node, start, end);

    int mid = (start + end) / 2;

    rangeChmin(node * 2, start, mid, l, r, x);
    rangeChmin(node * 2 + 1, mid + 1, end, l, r, x);

    pull(node);
}

// 2번 쿼리
void rangeChmax(int node, int start, int end,
                int l, int r, ll x) {

    if (end < l || r < start || tree[node].min1 >= x)
        return;

    if (l <= start && end <= r && tree[node].min2 > x) {
        applyChmax(node, x);
        return;
    }

    push(node, start, end);

    int mid = (start + end) / 2;

    rangeChmax(node * 2, start, mid, l, r, x);
    rangeChmax(node * 2 + 1, mid + 1, end, l, r, x);

    pull(node);
}

// 3번 쿼리
void rangeAdd(int node, int start, int end,
              int l, int r, ll x) {

    if (end < l || r < start)
        return;

    if (l <= start && end <= r) {
        applyAdd(node, start, end, x);
        return;
    }

    push(node, start, end);

    int mid = (start + end) / 2;

    rangeAdd(node * 2, start, mid, l, r, x);
    rangeAdd(node * 2 + 1, mid + 1, end, l, r, x);

    pull(node);
}

// 4번 쿼리
ll rangeSum(int node, int start, int end,
            int l, int r) {

    if (end < l || r < start)
        return 0;

    if (l <= start && end <= r)
        return tree[node].sum;

    push(node, start, end);

    int mid = (start + end) / 2;

    return rangeSum(node * 2, start, mid, l, r)
         + rangeSum(node * 2 + 1, mid + 1, end, l, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    A.resize(N + 1);
    tree.resize(4 * N + 4);

    for (int i = 1; i <= N; i++)
        cin >> A[i];

    build(1, 1, N);

    while (Q--) {
        int type, l, r;
        ll x;

        cin >> type >> l >> r;

        if (type == 1) {
            cin >> x;
            rangeChmin(1, 1, N, l, r, x);
        }
        else if (type == 2) {
            cin >> x;
            rangeChmax(1, 1, N, l, r, x);
        }
        else if (type == 3) {
            cin >> x;
            rangeAdd(1, 1, N, l, r, x);
        }
        else if (type == 4) {
            cout << rangeSum(1, 1, N, l, r) << '\n';
        }
    }

    return 0;
}