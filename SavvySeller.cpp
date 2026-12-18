#include <bits/stdc++.h>
using namespace std;

struct Meeting {
    int s, e;
    long long p;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Meeting> A(N);

    for (int i = 0; i < N; i++) {
        cin >> A[i].s >> A[i].e >> A[i].p;
    }

    // 종료 시간 기준 오름차순 정렬
    sort(A.begin(), A.end(), [](const Meeting& a, const Meeting& b) {
        return a.e < b.e;
    });

    vector<int> ends(N);

    for (int i = 0; i < N; i++) {
        ends[i] = A[i].e;
    }

    vector<long long> dp(N + 1, 0);

    for (int i = 1; i <= N; i++) {
        int j = upper_bound(
            ends.begin(),
            ends.begin() + i - 1,
            A[i - 1].s
        ) - ends.begin();//upperbound로 가져온 인덱스가 s값 이하인 원소의 개수
//j: 현재 회의를 선택했을 때 이전에 계산해둔 dp중 어느 것을 가져와야하는지 결정하는 변수
//어느 dp값까지는 현재의 미팅과 충돌없이 가져올 수 
//upper_bound(first, last, val): first이상 last미만
        dp[i] = max(dp[i- 1], dp[j] + A[i - 1].p);
    }// 처음 i개의 회의를 고려했을 때 얻을 수 있는 최대 이익
    //dp[3]은 3번째 회의를 선택한 결과가 아닌, 3번째 회의까지 고려한 결과임

    cout << dp[N] << '\n';

    return 0;
}
/*#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Meeting{
   ll s, e, p; 
};
int N;

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
   cin>>N;
   vector<Meeting>m(N);
   for(int i=0;i<N;i++)cin>>m[i].s>>m[i].e>>m[i].p;
   sort(m.begin(), m.end(), [](const Meeting&a, const Meeting &b){
     return a.e<b.e;
   });

   vector<ll>dp(N+1, 0);
   for(int i=1;i<=N;i++){
    int j = upper_bound(m.begin(), m.end(), m[i-1].s, [](ll val, const Meeting &a){
        return val<a.e;
    })- m.begin();
//upper_bound는 lower와 달리, 매개 변수와 return 수식 모두에서 val을 먼저 써야.
    dp[i]=max(dp[i-1], dp[j]+m[i-1].p);
   }
   cout<<dp[N]<<'\n';
    return 0;
}





*/