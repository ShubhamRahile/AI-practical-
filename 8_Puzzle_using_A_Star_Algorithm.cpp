#include<iostream>
#include<vector>
#include<queue>
#include<set>
#include<cmath>
using namespace std;

struct Node{
    vector<int> state;
    int g, h;
    Node* parent;

    int f() const {
        return g + h;
    }
};

// Manhattan Distance
int heuristic(vector<int> &start, vector<int> &goal){
    int h = 0;
    for(int i=0;i<9;i++){
        if(start[i] == -1) continue;

        for(int j=0;j<9;j++){
            if(start[i] == goal[j]){
                int x1 = i/3, y1 = i%3;
                int x2 = j/3, y2 = j%3;
                h += abs(x1-x2) + abs(y1-y2);
            }
        }
    }
    return h;
}

// Goal Check
bool isGoal(vector<int> &a, vector<int> &b){
    return a == b;
}

// Print State
void Print(vector<int> puzzle){
    for(int i=0;i<9;i++){
        if(i%3==0) cout<<"\n";
        if(puzzle[i]==-1) cout<<"_ ";
        else cout<<puzzle[i]<<" ";
    }
    cout<<"\n";
}

// Comparator for priority queue
struct Compare{
    bool operator()(Node* a, Node* b){
        return a->f() > b->f();
    }
};

// Generate Children
vector<vector<int>> getChildren(vector<int> state){
    vector<vector<int>> children;

    int empty;
    for(int i=0;i<9;i++)
        if(state[i]==-1)
            empty=i;

    int r=empty/3, c=empty%3;

    vector<pair<int,int>> moves = {
        {r, c-1}, {r, c+1},
        {r-1, c}, {r+1, c}
    };

    for(auto m : moves){
        int nr=m.first, nc=m.second;
        if(nr>=0 && nr<3 && nc>=0 && nc<3){
            vector<int> temp = state;
            swap(temp[empty], temp[nr*3+nc]);
            children.push_back(temp);
        }
    }
    return children;
}

// Print Path
void printPath(Node* node){
    if(node==NULL) return;
    printPath(node->parent);
    Print(node->state);
    cout<<"\n";
}

// Solvability Check
bool solvable(vector<int> &start){
    int inv=0;
    for(int i=0;i<9;i++){
        if(start[i]==-1) continue;
        for(int j=i+1;j<9;j++){
            if(start[j]==-1) continue;
            if(start[i]>start[j]) inv++;
        }
    }
    return inv%2==0;
}

// A* Algorithm
void solveEight(vector<int> start, vector<int> goal){

    priority_queue<Node*, vector<Node*>, Compare> open;
    set<vector<int>> closed;

    Node* startNode = new Node{start, 0, heuristic(start,goal), NULL};
    open.push(startNode);

    while(!open.empty()){

        Node* current = open.top();
        open.pop();

        if(isGoal(current->state, goal)){
            cout<<"\nSolved in "<<current->g<<" moves\n";
            printPath(current);
            return;
        }

        closed.insert(current->state);

        vector<vector<int>> children = getChildren(current->state);

        for(auto child : children){

            if(closed.find(child) != closed.end())
                continue;

            Node* newNode = new Node{
                child,
                current->g + 1,
                heuristic(child, goal),
                current
            };

            open.push(newNode);
        }
    }

    cout<<"No Solution Found\n";
}

int main(){
    vector<int> start(9), goal(9);

    cout<<"Enter Start State (-1 for blank): ";
    for(int i=0;i<9;i++) cin>>start[i];

    cout<<"Enter Goal State (-1 for blank): ";
    for(int i=0;i<9;i++) cin>>goal[i];

    if(!solvable(start)){
        cout<<"Impossible To Solve\n";
        return 0;
    }

    solveEight(start, goal);
    return 0;
}

/*

Enter Start State (-1 for blank):
1 2 3
4 5 6
7 -1 8

Enter Goal State (-1 for blank):
1 2 3
4 5 6
7 8 -1


*/