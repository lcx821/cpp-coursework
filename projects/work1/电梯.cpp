#include <iostream>
using namespace std;

int main_1(){
    int n;
    cin>>n;
    while(n){
        int now = 0;
        int ans = 0;
        for(int i = 0;i<n;i++){
            int next;
            cin>>next;
            int dis = next - now;
            now = next;
            if(dis>0){
                ans += dis * 6;
            }else{
                dis *= -1;
                ans += dis * 4;
            }
        }
        ans += (n-1) * 5;
        cout<<ans<<'\n';
        cin>>n;
    }
    return 0;
}