#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define yes cout << "YES" << '\n'
#define no cout << "NO" << '\n'
#define nl '\n'
#define pb push_back
#define pf push_front
using ll = long long;
using vi = vector<int>;
using li = list<int>;

template <typename T> using  pbds = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);

    int proc;cin>>proc;
    int pid[proc], at[proc], bt[proc], ct[proc], tat[proc], wt[proc], rt[proc];
    for(int i=0;i<proc;i++){
        pid[i]=i+1;
        cout<<"P"<<pid[i]<<" arrival time: ";cin>>at[i];
        cout<<"P"<<pid[i]<<" burst time: ";cin>>bt[i];
        rt[i]=bt[i];
    }
    int time = 0, done = 0;
    double totalCT = 0, totalTAT = 0, totalWT = 0;
    while(done!=proc){
        int best = -1;
        for(int i=0;i<proc;i++){
            if(at[i]<=time and rt[i]>0){
                if(best == -1 or rt[i]<rt[best]){
                    best = i;
                }
            }
        }
        if(best == -1){
            time++;
            continue;
        }
        rt[best]--;
        time++;
        if(rt[best] == 0){
            ct[best] = time;
            tat[best] = ct[best] - at[best];
            wt[best] = tat[best] - bt[best];
            done++;

            totalCT += ct[best];
            totalTAT += tat[best];
            totalWT += wt[best];
        }
    }
    cout << "\nPID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";
    cout << "-------------------------------------------------------------\n";
    for (int i = 0; i < proc; i++) {
        cout << "P" << pid[i] << "\t"
            << at[i] << "\t"
            << bt[i] << "\t"
            << ct[i] << "\t\t"
            << tat[i] << "\t\t"
            << wt[i] << "\n";
    }
    cout << "\nAverage Waiting Time: " << fixed << setprecision(2) << (totalWT / proc) << endl;
    cout << "Average Turnaround Time: " << fixed << setprecision(2) << (totalTAT / proc) << endl;
    return 0;
}