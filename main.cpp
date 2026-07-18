#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_set>
#include <algorithm>

using namespace std;

class SocialNetwork {
private:
    unordered_map<string, vector<string>> graph;

    void DFSUtil(string user, unordered_set<string>& visited) {
        visited.insert(user);
        cout << user << " ";

        for (string friendName : graph[user]) {
            if (!visited.count(friendName))
                DFSUtil(friendName, visited);
        }
    }

public:

    void addUser(string user) {
        if (graph.find(user) == graph.end()) {
            graph[user] = {};
            cout << "User Added Successfully!\n";
        } else {
            cout << "User already exists.\n";
        }
    }

    void addFriend(string u, string v) {

        if (graph.find(u) == graph.end() || graph.find(v) == graph.end()) {
            cout << "User not found.\n";
            return;
        }

        if(find(graph[u].begin(),graph[u].end(),v)==graph[u].end()){
            graph[u].push_back(v);
            graph[v].push_back(u);
            cout<<"Friend Added Successfully!\n";
        }
        else{
            cout<<"Already Friends.\n";
        }
    }

    void removeFriend(string u,string v){

        if(graph.find(u)==graph.end()||graph.find(v)==graph.end()){
            cout<<"User not found.\n";
            return;
        }

        graph[u].erase(remove(graph[u].begin(),graph[u].end(),v),graph[u].end());
        graph[v].erase(remove(graph[v].begin(),graph[v].end(),u),graph[v].end());

        cout<<"Friend Removed Successfully!\n";
    }

    void displayFriends(string user){

        if(graph.find(user)==graph.end()){
            cout<<"User not found.\n";
            return;
        }

        cout<<"\nFriends of "<<user<<":\n";

        if(graph[user].empty()){
            cout<<"No Friends.\n";
            return;
        }

        for(string x:graph[user])
            cout<<x<<endl;
    }

    void searchUser(string user){

        if(graph.find(user)!=graph.end())
            cout<<"User Found.\n";
        else
            cout<<"User Not Found.\n";
    }

    void mutualFriends(string a,string b){

        if(graph.find(a)==graph.end()||graph.find(b)==graph.end()){
            cout<<"User not found.\n";
            return;
        }

        unordered_set<string> s(graph[a].begin(),graph[a].end());

        cout<<"\nMutual Friends:\n";

        bool found=false;

        for(string x:graph[b]){
            if(s.count(x)){
                cout<<x<<endl;
                found=true;
            }
        }

        if(!found)
            cout<<"No Mutual Friends.\n";
    }

    void recommendFriends(string user){

        if(graph.find(user)==graph.end()){
            cout<<"User not found.\n";
            return;
        }

        unordered_set<string> direct(graph[user].begin(),graph[user].end());
        unordered_set<string> recommend;

        for(string f:graph[user]){
            for(string ff:graph[f]){
                if(ff!=user && !direct.count(ff))
                    recommend.insert(ff);
            }
        }

        cout<<"\nFriend Recommendations:\n";

        if(recommend.empty()){
            cout<<"No Recommendations Available.\n";
            return;
        }

        for(string x:recommend)
            cout<<x<<endl;
    }
    void BFS(string start){

        if(graph.find(start)==graph.end()){
            cout<<"User not found.\n";
            return;
        }

        unordered_set<string> visited;
        queue<string> q;

        visited.insert(start);
        q.push(start);

        cout<<"\nBFS Traversal:\n";

        while(!q.empty()){

            string curr=q.front();
            q.pop();

            cout<<curr<<" ";

            for(string x:graph[curr]){
                if(!visited.count(x)){
                    visited.insert(x);
                    q.push(x);
                }
            }
        }

        cout<<endl;
    }

    void DFS(string start){

        if(graph.find(start)==graph.end()){
            cout<<"User not found.\n";
            return;
        }

        unordered_set<string> visited;

        cout<<"\nDFS Traversal:\n";
        DFSUtil(start,visited);
        cout<<endl;
    }

    void displayNetwork(){

        cout<<"\n===== SOCIAL NETWORK =====\n";

        for(auto user:graph){

            cout<<user.first<<" -> ";

            for(string x:user.second)
                cout<<x<<" ";

            cout<<endl;
        }
    }

};

int main(){

    SocialNetwork sn;

    int choice;
    string user1,user2;

    do{

        cout<<"\n========== SOCIAL CONNECT ==========\n";
        cout<<"1. Add User\n";
        cout<<"2. Add Friend\n";
        cout<<"3. Remove Friend\n";
        cout<<"4. Display Friends\n";
        cout<<"5. Search User\n";
        cout<<"6. Mutual Friends\n";
        cout<<"7. Friend Recommendation\n";
        cout<<"8. BFS Traversal\n";
        cout<<"9. DFS Traversal\n";
        cout<<"10. Display Network\n";
        cout<<"0. Exit\n";

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){

        case 1:
            cout<<"Enter User Name: ";
            cin>>user1;
            sn.addUser(user1);
            break;

        case 2:
            cout<<"Enter First User: ";
            cin>>user1;
            cout<<"Enter Second User: ";
            cin>>user2;
            sn.addFriend(user1,user2);
            break;

        case 3:
            cout<<"Enter First User: ";
            cin>>user1;
            cout<<"Enter Second User: ";
            cin>>user2;
            sn.removeFriend(user1,user2);
            break;

        case 4:
            cout<<"Enter User Name: ";
            cin>>user1;
            sn.displayFriends(user1);
            break;

        case 5:
            cout<<"Enter User Name: ";
            cin>>user1;
            sn.searchUser(user1);
            break;

        case 6:
            cout<<"Enter First User: ";
            cin>>user1;
            cout<<"Enter Second User: ";
            cin>>user2;
            sn.mutualFriends(user1,user2);
            break;

        case 7:
            cout<<"Enter User Name: ";
            cin>>user1;
            sn.recommendFriends(user1);
            break;

        case 8:
            cout<<"Enter Starting User: ";
            cin>>user1;
            sn.BFS(user1);
            break;

        case 9:
            cout<<"Enter Starting User: ";
            cin>>user1;
            sn.DFS(user1);
            break;

        case 10:
            sn.displayNetwork();
            break;

        case 0:
            cout<<"Thank You!\n";
            break;

        default:
            cout<<"Invalid Choice!\n";
        }

    }while(choice!=0);

    return 0;
}