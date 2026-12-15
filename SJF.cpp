#include <bits/stdc++.h>
using namespace std;

#define yes cout << "YES" << '\n'
#define no cout << "NO" << '\n'
#define nl '\n'
#define pb push_back
#define pf push_front
using ll = long long;
using vi = vector<int>;
using li = list<int>;

int main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);

    int n;
    cout<<"Enter number of processes: ";
    cin>>n;
    int pid[n], at[n], bt[n], ct[n], tat[n], wt[n], done[n]={0};
    for(int i=0;i<n;i++){
        pid[i]=i+1;
        cout<<"P"<<pid[i]<<" arrival time: ";
        cin>>at[i];
        cout<<"P"<<pid[i]<<" burst time: ";
        cin>>bt[i];
    }
    int time=0, count=0;
    float total_time=0, total_tat=0, total_wt=0;
    while(count<n){
        int pick=-1;
        for(int i=0;i<n;i++){
            if(done[i]==0 and at[i]<=time)
                if(pick==-1 or bt[i]<bt[pick] or (bt[i]==bt[pick] and at[i]<at[pick]))
                    pick=i;
        }
        if(pick==-1){
            time++;
            continue;
        }
        done[pick]=1;
        time += bt[pick];
        ct[pick] = time;
        tat[pick] = ct[pick]-at[pick];
        wt[pick]= tat[pick] - bt[pick];
        count++;
        total_tat += tat[pick];
        total_wt += wt[pick];
    }
    cout << "\nPID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";
    cout << "-------------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t\t"
             << tat[i] << "\t\t"
             << wt[i] << "\n";
    }

    cout << "\nAverage Waiting Time: " << fixed << setprecision(2) << (total_wt / n) << endl;
    cout << "Average Turnaround Time: " << fixed << setprecision(2) << (total_tat / n) << endl;
    return 0;
}