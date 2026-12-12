/*
[문제] 조건부 스위치 조작

N개의 스위치가 존재한다.
각 스위치는 켜짐(1) 또는 꺼짐(0) 상태이다.

스위치들의 상태는 N비트 정수로 표현한다.

M개의 조작 방법이 주어진다.

각 조작 방법은 다음 세 정수로 구성된다.

on off flip

on   : 반드시 켜져 있어야 하는 스위치들의 비트마스크
off  : 반드시 꺼져 있어야 하는 스위치들의 비트마스크
flip : 상태를 반전시킬 스위치들의 비트마스크

on과 off의 조건을 모두 만족할 때만
해당 조작을 수행할 수 있다.

조작을 수행하면 flip에 해당하는 스위치들이 반전된다.
각 조작은 여러 번 사용할 수 있다.

초기 상태 S에서 목표 상태 T로 바꾸기 위한
최소 조작 횟수를 구하라.

불가능하다면 -1을 출력한다.

[입력]
N M
S T
M개의 줄에 on off flip

[제한 조건]
1 <= N <= 18
1 <= M <= 30
0 <= S, T, on, off, flip < 2^N
on과 off에는 공통으로 설정된 비트가 없다.

[예제 입력]
3 4
0 7
0 0 1
1 0 2
2 0 4
0 1 6

[예제 출력]
2

[예제 설명]
000 -> 110 -> 111

[시간복잡도]
O(M * 2^N)

[공간복잡도]
O(2^N)
*/

#include <bits/stdc++.h>
using namespace std;

struct Operation {
    int on;
    int off;
    int flip;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    int S, T;

    cin >> N >> M;
    cin >> S >> T;

    vector<Operation> ops(M);

    for (int i = 0; i < M; i++) {
        cin >> ops[i].on
            >> ops[i].off
            >> ops[i].flip;
    }

    // N개의 스위치로 표현할 수 있는 상태는 2^N개이다.
    vector<int> dist(1 << N, -1);

    queue<int> q;

    q.push(S);
    dist[S] = 0;

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        if (cur == T) {
            cout << dist[cur] << '\n';
            return 0;
        }

        for (const auto& op : ops) {

            // 켜져 있어야 하는 비트들이 모두 켜져 있는가?
            if ((cur & op.on) != op.on)
                continue;

            // 꺼져 있어야 하는 비트들이 모두 꺼져 있는가?
            if ((cur & op.off) != 0)
                continue;

            // XOR을 이용하여 지정된 비트들을 반전
            int next = cur ^ op.flip;

            if (dist[next] != -1)
                continue;

            dist[next] = dist[cur] + 1;
            q.push(next);
        }
    }

    cout << -1 << '\n';

    return 0;
}