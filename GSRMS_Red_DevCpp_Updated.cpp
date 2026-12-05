#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <fstream>
#include <limits>
#include <algorithm>
#include <cmath>
#include <cctype>
#include <ctime>
#include <cstdlib>
using namespace std;

// Convert text to integer without relying on std::stoi (older Dev-C++ support).
int safeAtoi(const string &s, size_t *used = NULL) {
    stringstream ss(s);
    long value;
    if (!(ss >> value)) {
        if (used) *used = 0;
        return 0;
    }
    ss >> ws;
    if (!ss.eof() || value < numeric_limits<int>::min() ||
        value > numeric_limits<int>::max()) {
        if (used) *used = 0;
        return 0;
    }
    if (used) *used = s.size();
    return static_cast<int>(value);
}

// ============================================================
// GOVERNMENT SERVICE REQUEST MANAGEMENT SYSTEM (GSRMS)
// Educational C++11-compatible project. Core DSA structures are implemented
// manually; STL strings/streams are used for input and file I/O.
// ============================================================
string lowerText(string s) {
    for (size_t i = 0; i < s.length(); ++i) {
        s[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}
string cleanField(string s) {
    for (size_t i = 0; i < s.length(); ++i) {
        if (s[i] == '|') s[i] = '/';
    }
    return s;
}
int readInt(const string &prompt, int low, int high) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            if (x >= low && x <= high) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return x;
            }
            cout << "Enter a number from " << low << " to " << high << ".\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            if (cin.eof()) {
                cout << "\nInput closed. Exiting program.\n";
                std::exit(0);
            }
            cout << "Invalid input. Please enter a whole number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}
string readLine(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}
struct Citizen {
    int id {
    };
    string name, phone, address;
};
struct Request {
    int id {
    };
    int citizenId {
    };
    string category, department, description, status;
    int priority {
        2
    };
    // 1=Critical, 2=High, 3=Medium, 4=Low
    string submitted;
};
string priorityName(int p) {
    switch (p) {
        case 1: return "Critical";
        case 2: return "High";
        case 3: return "Medium";
        default: return "Low";
    }
}
string nowText() {
    time_t t = time(NULL);
    tm *lt = localtime(&t);
    char b[32];
    strftime(b, sizeof(b), "%Y-%m-%d %H:%M", lt);
    return b;
}
void printRequest(const Request &r) {
    cout << "ID: " << r.id << " | Citizen: " << r.citizenId << " | " << r.category
    << " | Dept: " << r.department << " | Priority: " << priorityName(r.priority)
    << " | Status: " << r.status << "\n  Description: " << r.description << "\n";
}
// -------------------- Singly linked list: citizens --------------------
class CitizenList {
    struct Node {
        Citizen data;
        Node *next;
        Node(const Citizen &c):data(c),next(NULL) {
        }
    };
    Node *head = NULL;
    public:
    ~CitizenList() {
        clear();
    }
    void clear() {
        while(head) {
            Node *t=head;
            head=head->next;
            delete t;
        }
    }
    bool add(const Citizen &c) {
        if (find(c.id)) return false;
        Node *n=new Node(c);
        n->next=head;
        head=n;
        return true;
    }
    Citizen* find(int id) {
        for(Node*p=head;p;p=p->next) if(p->data.id==id) return &p->data;
        return NULL;
    }
    int count() const {
        int total = 0;
        for (Node *p = head; p; p = p->next) ++total;
        return total;
    }
    void display() const {
        if(!head) {
            cout<<"No citizens registered.\n";
            return;
        }
        for(Node*p=head;p;p=p->next) cout<<"Citizen #"<<p->data.id<<" | "<<p->data.name<<" | "<<p->data.phone<<" | "<<p->data.address<<"\n";
    }
    void save(ofstream &out) const {
        for(Node*p=head;p;p=p->next) out<<p->data.id<<'|'<<cleanField(p->data.name)<<'|'<<cleanField(p->data.phone)<<'|'<<cleanField(p->data.address)<<"\n";
    }
    bool loadLine(const string &line) {
        stringstream ss(line);
        string a, b, c, d;
        if (!(getline(ss, a, '|') && getline(ss, b, '|') &&
        getline(ss, c, '|') && getline(ss, d))) return false;
        try {
            size_t used = 0;
            int id = safeAtoi(a, &used);
            if (used != a.size() || id <= 0 || b.empty()) return false;
            Citizen citizen;
            citizen.id = id;
            citizen.name = b;
            citizen.phone = c;
            citizen.address = d;
            return add(citizen);
        }
        catch (...) {
            return false;
        }
    }
};
// -------------------- Request linked list and management --------------------
class RequestList {
    struct Node {
        Request data;
        Node *next;
        Node(const Request&r):data(r),next(NULL) {
        }
    };
    Node *head=NULL;
    public:
    ~RequestList() {
        clear();
    }
    void clear() {
        while(head) {
            Node*t=head;
            head=head->next;
            delete t;
        }
    }
    bool add(const Request&r) {
        if(find(r.id))return false;
        Node*n=new Node(r);
        if(!head)head=n;
        else {
            Node*p=head;
            while(p->next)p=p->next;
            p->next=n;
        }
        return true;
    }
    Request* find(int id) {
        for(Node*p=head;p;p=p->next)if(p->data.id==id)return &p->data;
        return NULL;
    }
    const Request* find(int id)const {
        for(Node*p=head;p;p=p->next)if(p->data.id==id)return &p->data;
        return NULL;
    }
    int count()const {
        int n=0;
        for(Node*p=head;p;p=p->next)++n;
        return n;
    }
    void display()const {
        if(!head) {
            cout<<"No requests found.\n";
            return;
        }
        for(Node*p=head;p;p=p->next)printRequest(p->data);
    }
    Request* toArray(int &n) {
        n=count();
        Request*a=(n?new Request[n]:NULL);
        int i=0;
        for(Node*p=head;p;p=p->next)a[i++]=p->data;
        return a;
    }
    void save(ofstream&out)const {
        for(Node*p=head;p;p=p->next) {
            const Request&r=p->data;
            out << r.id << '|' << r.citizenId << '|'
                << cleanField(r.category) << '|'
                << cleanField(r.department) << '|'
                << cleanField(r.description) << '|'
                << cleanField(r.status) << '|'
                << r.priority << '|'
                << cleanField(r.submitted) << "\n";
        }
    }
    bool loadLine(const string &line) {
        stringstream ss(line);
        string f[8];
        for (int i = 0; i < 8; ++i) {
            if (!getline(ss, f[i], '|')) return false;
        }
        try {
            Request r;
            size_t usedId = 0, usedCitizen = 0, usedPriority = 0;
            r.id = safeAtoi(f[0], &usedId);
            r.citizenId = safeAtoi(f[1], &usedCitizen);
            r.priority = safeAtoi(f[6], &usedPriority);
            if (usedId != f[0].size() || usedCitizen != f[1].size() ||
            usedPriority != f[6].size() || r.id <= 0 || r.citizenId <= 0 ||
            r.priority < 1 || r.priority > 4 || f[2].empty() ||
            f[3].empty() || f[5].empty()) return false;
            r.category = f[2];
            r.department = f[3];
            r.description = f[4];
            r.status = f[5];
            r.submitted = f[7];
            return add(r);
        }
        catch (...) {
            return false;
        }
    }
};
// -------------------- Stack: status history / undo --------------------
class HistoryStack {
    struct Node {
        int requestId;
        string oldStatus,newStatus,when;
        Node*next;
        Node(int id,string a,string b):requestId(id),oldStatus(a),newStatus(b),when(nowText()),next(NULL) {
        }
    };
    Node*topNode=NULL;
    public:
    ~HistoryStack() {
        while(topNode) {
            Node*t=topNode;
            topNode=topNode->next;
            delete t;
        }
    }
    void push(int id,const string&a,const string&b) {
        Node*n=new Node(id,a,b);
        n->next=topNode;
        topNode=n;
    }
    bool pop(int&id,string&oldS,string&newS) {
        if(!topNode)return false;
        Node*t=topNode;
        id=t->requestId;
        oldS=t->oldStatus;
        newS=t->newStatus;
        topNode=t->next;
        delete t;
        return true;
    }
    void display()const {
        if(!topNode) {
            cout<<"No status history in this session.\n";
            return;
        }
        for(Node*p=topNode;p;p=p->next)cout<<"Request #"<<p->requestId<<": "<<p->oldStatus<<" -> "<<p->newStatus<<" at "<<p->when<<"\n";
    }
};
// -------------------- Simple queue and circular queue --------------------
class RequestQueue {
    struct Node {
        int id;
        Node*next;
        Node(int x):id(x),next(NULL) {
        }
    };
    Node *frontNode=NULL,*rearNode=NULL;
    public:
    ~RequestQueue() {
        int x;
        while(dequeue(x)) {
        }
    }
    void enqueue(int x) {
        Node*n=new Node(x);
        if(!rearNode)frontNode=rearNode=n;
        else {
            rearNode->next=n;
            rearNode=n;
        }
    }
    bool dequeue(int&x) {
        if(!frontNode)return false;
        Node*t=frontNode;
        x=t->id;
        frontNode=frontNode->next;
        if(!frontNode)rearNode=NULL;
        delete t;
        return true;
    }
    bool empty()const {
        return frontNode==NULL;
    }
    void display()const {
        if(empty()) {
            cout<<"Queue is empty.\n";
            return;
        }
        for(Node*p=frontNode;p;p=p->next)cout<<p->id<<" ";
        cout<<"(front to rear)\n";
    }
};
class CircularQueue {
    int *a;
    int cap,front,rear,count;
    public:
    explicit CircularQueue(int c=10000):a(new int[c]),cap(c),front(0),rear(-1),count(0) {
    }
    ~CircularQueue() {
        delete[]a;
    }
    bool enqueue(int x) {
        if(count==cap)return false;
        rear=(rear+1)%cap;
        a[rear]=x;
        ++count;
        return true;
    }
    bool dequeue(int&x) {
        if(!count)return false;
        x=a[front];
        front=(front+1)%cap;
        --count;
        return true;
    }
    void display()const {
        if(!count) {
            cout<<"Circular queue empty.\n";
            return;
        }
        for(int i=0;i<count;i++)cout<<a[(front+i)%cap]<<" ";
        cout<<"\n";
    }
};
// -------------------- Priority queues: linked list and binary max heap --------------------
class LinkedPriorityQueue {
    struct Node {
        int id,priority;
        Node*next;
        Node(int i,int p):id(i),priority(p),next(NULL) {
        }
    };
    Node*head=NULL;
    public:
    ~LinkedPriorityQueue() {
        while(head) {
            Node*t=head;
            head=head->next;
            delete t;
        }
    }
    void push(int id,int p) {
        Node*n=new Node(id,p);
        if(!head||p<head->priority) {
            n->next=head;
            head=n;
        }
        else {
            Node*c=head;
            while(c->next&&c->next->priority<=p)c=c->next;
            n->next=c->next;
            c->next=n;
        }
    }
    bool pop(int&id) {
        if(!head)return false;
        Node*t=head;
        id=t->id;
        head=t->next;
        delete t;
        return true;
    }
    void display()const {
        if(!head) {
            cout<<"Priority queue empty.\n";
            return;
        }
        for(Node*p=head;p;p=p->next)cout<<"#"<<p->id<<"(priority "<<p->priority<<") ";
        cout<<"\n";
    }
};
class MaxHeap {
    struct Item {
        int id,priority;
    };
    Item *a;
    int n,cap;
    void swapItem(int i,int j) {
        Item t=a[i];
        a[i]=a[j];
        a[j]=t;
    }
    public:
    explicit MaxHeap(int c=10000):a(new Item[c]),n(0),cap(c) {
    }
    ~MaxHeap() {
        delete[]a;
    }
    bool push(int id,int priority) {
        if(n==cap)return false;
        int i=n++;
        a[i]= {
            id,priority
        };
        while(i>0) {
            int p=(i-1)/2;
            if(a[p].priority>=a[i].priority)break;
            swapItem(i,p);
            i=p;
        }
        return true;
    }
    bool pop(int&id) {
        if(!n)return false;
        id=a[0].id;
        a[0]=a[--n];
        int i=0;
        while(true) {
            int l=2*i+1,r=l+1,b=i;
            if(l<n&&a[l].priority>a[b].priority)b=l;
            if(r<n&&a[r].priority>a[b].priority)b=r;
            if(b==i)break;
            swapItem(i,b);
            i=b;
        }
        return true;
    }
    void display()const {
        if(!n) {
            cout<<"Heap empty.\n";
            return;
        }
        for(int i=0;i<n;i++)cout<<"#"<<a[i].id<<"(score "<<a[i].priority<<") ";
        cout<<"\n";
    }
};
// -------------------- BST request ID index --------------------
class BST {
    struct Node {
        int key;
        Node*l,*r;
        Node(int k):key(k),l(NULL),r(NULL) {
        }
    };
    Node*root=NULL;
    Node*insert(Node*n,int k) {
        if(!n)return new Node(k);
        if(k<n->key)n->l=insert(n->l,k);
        else if(k>n->key)n->r=insert(n->r,k);
        return n;
    }
    bool search(Node*n,int k)const {
        return n&&(n->key==k|| (k<n->key?search(n->l,k):search(n->r,k)));
    }
    void inorder(Node*n)const {
        if(!n)return;
        inorder(n->l);
        cout<<n->key<<" ";
        inorder(n->r);
    }
    void clear(Node*n) {
        if(!n)return;
        clear(n->l);
        clear(n->r);
        delete n;
    }
    public:~BST() {
        clear(root);
    }
    void insert(int k) {
        root=insert(root,k);
    }
    bool search(int k)const {
        return search(root,k);
    }
    void display()const {
        inorder(root);
        cout<<"\n";
    }
};
// -------------------- AVL tree --------------------
class AVLTree {
    struct Node {
        int key,h;
        Node*l,*r;
        Node(int k):key(k),h(1),l(NULL),r(NULL) {
        }
    };
    Node*root=NULL;
    int height(Node*n) {
        return n?n->h:0;
    }
    int balance(Node*n) {
        return n?height(n->l)-height(n->r):0;
    }
    void update(Node*n) {
        n->h=1+max(height(n->l),height(n->r));
    }
    Node*rightRotate(Node*y) {
        Node*x=y->l;
        Node*t=x->r;
        x->r=y;
        y->l=t;
        update(y);
        update(x);
        return x;
    }
    Node*leftRotate(Node*x) {
        Node*y=x->r;
        Node*t=y->l;
        y->l=x;
        x->r=t;
        update(x);
        update(y);
        return y;
    }
    Node*insert(Node*n,int k) {
        if(!n)return new Node(k);
        if(k<n->key)n->l=insert(n->l,k);
        else if(k>n->key)n->r=insert(n->r,k);
        else return n;
        update(n);
        int b=balance(n);
        if(b>1&&k<n->l->key)return rightRotate(n);
        if(b< -1&&k>n->r->key)return leftRotate(n);
        if(b>1&&k>n->l->key) {
            n->l=leftRotate(n->l);
            return rightRotate(n);
        }
        if(b< -1&&k<n->r->key) {
            n->r=rightRotate(n->r);
            return leftRotate(n);
        }
        return n;
    }
    bool search(Node*n,int k)const {
        return n&&(n->key==k||(k<n->key?search(n->l,k):search(n->r,k)));
    }
    void inorder(Node*n)const {
        if(!n)return;
        inorder(n->l);
        cout<<n->key<<" ";
        inorder(n->r);
    }
    void clear(Node*n) {
        if(!n)return;
        clear(n->l);
        clear(n->r);
        delete n;
    }
    public:~AVLTree() {
        clear(root);
    }
    void insert(int k) {
        root=insert(root,k);
    }
    bool search(int k)const {
        return search(root,k);
    }
    void display()const {
        inorder(root);
        cout<<"\n";
    }
};
// -------------------- Multi-way search tree (2-3 tree demonstration) --------------------
class TwoThreeTree {
    struct Node {
        int keys[3],n;
        Node*child[4];
        bool leaf;
        Node(bool l):n(0),leaf(l) {
            for(int i=0;i<4;i++)child[i]=NULL;
        }
    };
    Node*root=NULL;
    // B-tree of minimum degree 2 (a 2-3-4 multi-way search tree).
    void insertNonFull(Node*x,int k) {
        int i=x->n-1;
        if(x->leaf) {
            while(i>=0&&k<x->keys[i]) {
                x->keys[i+1]=x->keys[i];
                i--;
            }
            if(i>=0&&x->keys[i]==k)return;
            x->keys[i+1]=k;
            x->n++;
        }
        else {
            while(i>=0&&k<x->keys[i])i--;
            i++;
            if(x->child[i]->n==3) {
                splitFullChild(x,i);
                if(k>x->keys[i])i++;
            }
            insertNonFull(x->child[i],k);
        }
    }
    void splitFullChild(Node*x,int i) {
        Node*y=x->child[i];
        Node*z=new Node(y->leaf);
        z->n=1;
        z->keys[0]=y->keys[2];
        if(!y->leaf) {
            z->child[0]=y->child[2];
            z->child[1]=y->child[3];
        }
        int mid=y->keys[1];
        y->n=1;
        for(int j=x->n;j>=i+1;j--)x->child[j+1]=x->child[j];
        x->child[i+1]=z;
        for(int j=x->n-1;j>=i;j--)x->keys[j+1]=x->keys[j];
        x->keys[i]=mid;
        x->n++;
    }
    bool search(Node*x,int k)const {
        if(!x)return false;
        int i=0;
        while(i<x->n&&k>x->keys[i])i++;
        if(i<x->n&&k==x->keys[i])return true;
        return x->leaf?false:search(x->child[i],k);
    }
    void traverse(Node*x)const {
        if(!x)return;
        for(int i=0;i<x->n;i++) {
            if(!x->leaf)traverse(x->child[i]);
            cout<<x->keys[i]<<" ";
        }
        if(!x->leaf)traverse(x->child[x->n]);
    }
    void clear(Node*x) {
        if(!x)return;
        for(int i=0;i<=x->n;i++)clear(x->child[i]);
        delete x;
    }
    public:~TwoThreeTree() {
        clear(root);
    }
    void insert(int k) {
        if(!root) {
            root=new Node(true);
            root->keys[0]=k;
            root->n=1;
            return;
        }
        if(search(root,k))return;
        if(root->n==3) {
            Node*s=new Node(false);
            s->child[0]=root;
            splitFullChild(s,0);
            root=s;
        }
        insertNonFull(root,k);
    }
    bool search(int k)const {
        return search(root,k);
    }
    void display()const {
        traverse(root);
        cout<<"\n";
    }
};
// -------------------- Hash table with separate chaining and rehashing --------------------
class HashTable {
    struct Node {
        int key;
        Node*next;
        Node(int k):key(k),next(NULL) {
        }
    };
    Node**table;
    int cap,sz;
    int hash(int k) const {
        int value = k % cap;
        return value < 0 ? value + cap : value;
    }
    void rehash() {
        int old=cap;
        Node**oldT=table;
        cap*=2;
        table=new Node*[cap]();
        sz=0;
        for(int i=0;i<old;i++) {
            Node*p=oldT[i];
            while(p) {
                insert(p->key);
                Node*t=p;
                p=p->next;
                delete t;
            }
        }
        delete[]oldT;
    }
    public:explicit HashTable(int c=11):cap(c),sz(0) {
        table=new Node*[cap]();
    }
    ~HashTable() {
        clear();
        delete[]table;
    }
    void clear() {
        for(int i=0;i<cap;i++) {
            while(table[i]) {
                Node*t=table[i];
                table[i]=t->next;
                delete t;
            }
        }
        sz=0;
    }
    void insert(int k) {
        if(search(k))return;
        int h=hash(k);
        Node*n=new Node(k);
        n->next=table[h];
        table[h]=n;
        sz++;
        if(sz*1.0/cap>0.75)rehash();
    }
    bool search(int k)const {
        int h=hash(k);
        for(Node*p=table[h];p;p=p->next)if(p->key==k)return true;
        return false;
    }
    bool erase(int k) {
        int h=hash(k);
        Node*p=table[h],*prev=NULL;
        while(p) {
            if(p->key==k) {
                if(prev)prev->next=p->next;
                else table[h]=p->next;
                delete p;
                sz--;
                return true;
            }
            prev=p;
            p=p->next;
        }
        return false;
    }
    void display()const {
        for(int i=0;i<cap;i++) {
            cout<<i<<": ";
            for(Node*p=table[i];p;p=p->next)cout<<p->key<<" -> ";
            cout<<"NULL\n";
        }
        cout<<"Capacity="<<cap<<", entries="<<sz<<"\n";
    }
};
// -------------------- Graph: adjacency matrix/list, BFS DFS Dijkstra Prim topo --------------------
class Graph {
    static const int N=5;
    string names[N]= {
        "Municipal Administration","Water Supply","Road Maintenance","Sanitation","Streetlights"
    };
    int w[N][N];
    public:
    Graph() {
        for(int i=0;i<N;i++)for(int j=0;j<N;j++)w[i][j]=(i==j?0:0);
        addEdge(0,1,3);
        addEdge(0,2,4);
        addEdge(0,3,2);
        addEdge(0,4,5);
        addEdge(1,3,2);
        addEdge(2,4,3);
    }
    void addEdge(int a,int b,int cost) {
        if(a>=0&&a<N&&b>=0&&b<N&&a!=b)w[a][b]=w[b][a]=cost;
    }
    void show()const {
        cout<<"Departments: ";
        for(int i=0;i<N;i++)cout<<i<<"="<<names[i]<<"  ";
        cout<<"\nAdjacency matrix (0 means no edge):\n";
        for(int i=0;i<N;i++) {
            for(int j=0;j<N;j++)cout<<setw(3)<<w[i][j];
            cout<<"\n";
        }
    }
    void bfs(int s)const {
        bool seen[N]= {
        };
        int q[N],f=0,r=0;
        q[r++]=s;
        seen[s]=true;
        cout<<"BFS: ";
        while(f<r) {
            int u=q[f++];
            cout<<names[u]<<" -> ";
            for(int v=0;v<N;v++)if(w[u][v]&&!seen[v]) {
                seen[v]=true;
                q[r++]=v;
            }
        }
        cout<<"END\n";
    }
    void dfsUtil(int u,bool seen[])const {
        seen[u]=true;
        cout<<names[u]<<" -> ";
        for(int v=0;v<N;v++)if(w[u][v]&&!seen[v])dfsUtil(v,seen);
    }
    void dfs(int s)const {
        bool seen[N]= {
        };
        cout<<"DFS: ";
        dfsUtil(s,seen);
        cout<<"END\n";
    }
    void dijkstra(int s)const {
        const int INF=1000000000;
        int d[N],used[N]= {
        };
        for(int i=0;i<N;i++)d[i]=INF;
        d[s]=0;
        for(int k=0;k<N;k++) {
            int u=-1;
            for(int i=0;i<N;i++)if(!used[i]&&(u==-1||d[i]<d[u]))u=i;
            if(u==-1||d[u]==INF)break;
            used[u]=1;
            for(int v=0;v<N;v++)if(w[u][v]&&!used[v]&&d[u]+w[u][v]<d[v]) {
                d[v]=d[u]+w[u][v];
            }
        }
        cout<<"Shortest distances from "<<names[s]<<":\n";
        for(int i=0;i<N;i++)cout<<names[i]<<": "<<(d[i]==INF?-1:d[i])<<"\n";
    }
    void prim()const {
        bool used[N]= {
        };
        int key[N],par[N];
        for(int i=0;i<N;i++) {
            key[i]=1000000000;
            par[i]=-1;
        }
        key[0]=0;
        int total=0;
        cout<<"Minimum Spanning Tree edges:\n";
        for(int k=0;k<N;k++) {
            int u=-1;
            for(int i=0;i<N;i++)if(!used[i]&&(u==-1||key[i]<key[u]))u=i;
            if(u==-1||key[u]==1000000000)break;
            used[u]=true;
            if(par[u]!=-1) {
                cout<<names[par[u]]<<" -- "<<names[u]<<" : "<<key[u]<<"\n";
                total+=key[u];
            }
            for(int v=0;v<N;v++)if(w[u][v]&&!used[v]&&w[u][v]<key[v])key[v]=w[u][v],par[v]=u;
        }
        cout<<"Total connection cost: "<<total<<"\n";
    }
    void topo()const {
        // illustrative directed dependency order; undirected service graph is not used here
        int adj[5][5]= {
        };
        int indeg[5]= {
        };
        int edges[][2]= {
            {
                0,1
            }
            , {
                0,2
            }
            , {
                1,3
            }
            , {
                2,4
            }
        };
        for(int i=0; i<(int)(sizeof(edges)/sizeof(edges[0])); i++) {
            int from = edges[i][0];
            int to = edges[i][1];
            adj[from][to]=1;
            indeg[to]++;
        }
        int q[5],f=0,r=0;
        for(int i=0;i<5;i++)if(!indeg[i])q[r++]=i;
        int done=0;
        cout<<"Topological dependency order: ";
        while(f<r) {
            int u=q[f++];
            cout<<names[u]<<" -> ";
            done++;
            for(int v=0;v<5;v++)if(adj[u][v]&&--indeg[v]==0)q[r++]=v;
        }
        if(done<5)cout<<"cycle detected";
        else cout<<"END";
        cout<<"\n";
    }
};
// -------------------- Sorting algorithms (array of Request) --------------------
int sortKey(const Request&r,int field) {
    if(field==1)return r.id;
    if(field==2)return r.priority;
    if(field==3)return r.citizenId;
    return r.id;
}
void bubbleSort(Request a[],int n,int f) {
    for(int i=0;i<n-1;i++)for(int j=0;j<n-i-1;j++)if(sortKey(a[j],f)>sortKey(a[j+1],f))swap(a[j],a[j+1]);
}
void insertionSort(Request a[],int n,int f) {
    for(int i=1;i<n;i++) {
        Request x=a[i];
        int j=i-1;
        while(j>=0&&sortKey(a[j],f)>sortKey(x,f)) {
            a[j+1]=a[j];
            j--;
        }
        a[j+1]=x;
    }
}
void selectionSort(Request a[],int n,int f) {
    for(int i=0;i<n-1;i++) {
        int m=i;
        for(int j=i+1;j<n;j++)if(sortKey(a[j],f)<sortKey(a[m],f))m=j;
        swap(a[i],a[m]);
    }
}
void combSort(Request a[],int n,int f) {
    int gap=n;
    bool swapped=true;
    while(gap>1||swapped) {
        gap=max(1,(gap*10)/13);
        swapped=false;
        for(int i=0;i+gap<n;i++)if(sortKey(a[i],f)>sortKey(a[i+gap],f)) {
            swap(a[i],a[i+gap]);
            swapped=true;
        }
    }
}
void shellSort(Request a[],int n,int f) {
    for(int gap=n/2;gap>0;gap/=2)for(int i=gap;i<n;i++) {
        Request x=a[i];
        int j=i;
        while(j>=gap&&sortKey(a[j-gap],f)>sortKey(x,f)) {
            a[j]=a[j-gap];
            j-=gap;
        }
        a[j]=x;
    }
}
void mergeParts(Request a[],Request tmp[],int l,int m,int r,int f) {
    int i=l,j=m+1,k=l;
    while(i<=m&&j<=r)tmp[k++]=(sortKey(a[i],f)<=sortKey(a[j],f)?a[i++]:a[j++]);
    while(i<=m)tmp[k++]=a[i++];
    while(j<=r)tmp[k++]=a[j++];
    for(i=l;i<=r;i++)a[i]=tmp[i];
}
void mergeRec(Request a[],Request tmp[],int l,int r,int f) {
    if(l>=r)return;
    int m=(l+r)/2;
    mergeRec(a,tmp,l,m,f);
    mergeRec(a,tmp,m+1,r,f);
    mergeParts(a,tmp,l,m,r,f);
}
void mergeSort(Request a[],int n,int f) {
    if(n<2)return;
    Request*tmp=new Request[n];
    mergeRec(a,tmp,0,n-1,f);
    delete[]tmp;
}
int partitionReq(Request a[],int low,int high,int f) {
    int pivot=sortKey(a[high],f),i=low-1;
    for(int j=low;j<high;j++)if(sortKey(a[j],f)<=pivot)swap(a[++i],a[j]);
    swap(a[i+1],a[high]);
    return i+1;
}
void quickRec(Request a[],int l,int r,int f) {
    if(l<r) {
        int p=partitionReq(a,l,r,f);
        quickRec(a,l,p-1,f);
        quickRec(a,p+1,r,f);
    }
}
void quickSort(Request a[],int n,int f) {
    quickRec(a,0,n-1,f);
}
void countingSort(Request a[],int n,int f) {
    if(!n)return;
    int mn=sortKey(a[0],f),mx=mn;
    for(int i=1;i<n;i++) {
        mn=min(mn,sortKey(a[i],f));
        mx=max(mx,sortKey(a[i],f));
    }
    if(mx-mn>100000) {
        cout<<"Key range too large for Counting Sort; use another algorithm.\n";
        return;
    }
    int range=mx-mn+1;
    int*c=new int[range]();
    Request*out=new Request[n];
    for(int i=0;i<n;i++)c[sortKey(a[i],f)-mn]++;
    for(int i=1;i<range;i++)c[i]+=c[i-1];
    for(int i=n-1;i>=0;i--) {
        int k=sortKey(a[i],f)-mn;
        out[--c[k]]=a[i];
    }
    for(int i=0;i<n;i++)a[i]=out[i];
    delete[]c;
    delete[]out;
}
void radixSort(Request a[],int n,int f) {
    if(!n)return;
    for(int i=0;i<n;i++) {
        if(sortKey(a[i],f)<0) {
            cout<<"Radix Sort requires non-negative keys.\n";
            return;
        }
    }
    // LSD radix for nonnegative integer keys
    int mx=0;
    for(int i=0;i<n;i++)mx=max(mx,sortKey(a[i],f));
    Request*out=new Request[n];
    for(long long exp=1;mx/exp>0;exp*=10) {
        int c[10]= {
        };
        for(int i=0;i<n;i++)c[(sortKey(a[i],f)/exp)%10]++;
        for(int i=1;i<10;i++)c[i]+=c[i-1];
        for(int i=n-1;i>=0;i--) {
            int d=(sortKey(a[i],f)/exp)%10;
            out[--c[d]]=a[i];
        }
        for(int i=0;i<n;i++)a[i]=out[i];
    }
    delete[]out;
}
void bucketSort(Request a[],int n,int f) {
    if(n<2)return;
    int mn=sortKey(a[0],f),mx=mn;
    for(int i=1;i<n;i++) {
        mn=min(mn,sortKey(a[i],f));
        mx=max(mx,sortKey(a[i],f));
    }
    if(mn<0) {
        cout<<"Bucket Sort demo supports non-negative keys only.\n";
        return;
    }
    const int B=10;
    Request**b=new Request*[B];
    int sizes[B]= {
    };
    for(int i=0;i<B;i++)b[i]=new Request[n];
    long long range=(long long)mx+1;
    for(int i=0;i<n;i++) {
        int idx=(int)((long long)sortKey(a[i],f)*B/range);
        if(idx>=B)idx=B-1;
        b[idx][sizes[idx]++]=a[i];
    }
    int k=0;
    for(int z=0;z<B;z++) {
        insertionSort(b[z],sizes[z],f);
        for(int j=0;j<sizes[z];j++)a[k++]=b[z][j];
        delete[]b[z];
    }
    delete[]b;
}
void showSorted(Request*a,int n) {
    for(int i=0;i<n;i++)printRequest(a[i]);
}
// -------------------- Searching algorithms --------------------
int linearSearch(Request a[],int n,int id) {
    for(int i=0;i<n;i++)if(a[i].id==id)return i;
    return -1;
}
int binarySearchReq(Request a[],int n,int id) {
    int l=0,r=n-1;
    while(l<=r) {
        int m=l+(r-l)/2;
        if(a[m].id==id)return m;
        if(a[m].id<id)l=m+1;
        else r=m-1;
    }
    return -1;
}
int interpolationSearch(Request a[],int n,int id) {
    int l=0,r=n-1;
    while(l<=r&&id>=a[l].id&&id<=a[r].id) {
        if(a[l].id==a[r].id)return a[l].id==id?l:-1;
        long long pos=l+((long long)(id-a[l].id)*(r-l))/(a[r].id-a[l].id);
        if(pos<l||pos>r)break;
        if(a[pos].id==id)return (int)pos;
        if(a[pos].id<id)l=(int)pos+1;
        else r=(int)pos-1;
    }
    return -1;
}
// -------------------- String matching: brute force, Rabin-Karp, BM, KMP --------------------
int bruteForce(const string&t,const string&p) {
    if(p.empty())return 0;
    for(size_t i=0;i+p.size()<=t.size();i++) {
        size_t j=0;
        while(j<p.size()&&t[i+j]==p[j])j++;
        if(j==p.size())return (int)i;
    }
    return -1;
}
int rabinKarp(const string&t,const string&p) {
    if(p.empty())return 0;
    if(p.size()>t.size())return -1;
    const int q=101,d=256;
    long long ph=0,th=0,h=1;
    for(size_t i=0;i+1<p.size();i++)h=(h*d)%q;
    for(size_t i=0;i<p.size();i++) {
        ph=(d*ph+(unsigned char)p[i])%q;
        th=(d*th+(unsigned char)t[i])%q;
    }
    for(size_t i=0;i+p.size()<=t.size();i++) {
        if(ph==th&&t.compare(i,p.size(),p)==0)return (int)i;
        if(i+p.size()<t.size()) {
            th=(d*(th-(unsigned char)t[i]*h)+(unsigned char)t[i+p.size()])%q;
            if(th<0)th+=q;
        }
    }
    return -1;
}
int boyerMoore(const string&t,const string&p) {
    if(p.empty())return 0;
    if(p.size()>t.size())return -1;
    int bad[256];
    for(int i=0; i<256; i++) bad[i]=-1;
    for(int i=0;i<(int)p.size();i++)bad[(unsigned char)p[i]]=i;
    int s=0;
    while(s<=(int)t.size()-(int)p.size()) {
        int j=(int)p.size()-1;
        while(j>=0&&p[j]==t[s+j])j--;
        if(j<0)return s;
        s+=max(1,j-bad[(unsigned char)t[s+j]]);
    }
    return -1;
}
int kmpSearch(const string&t,const string&p) {
    if(p.empty())return 0;
    int m=(int)p.size();
    int*lps=new int[m];
    lps[0]=0;
    for(int i=1,len=0;i<m;) {
        if(p[i]==p[len])lps[i++]=++len;
        else if(len)len=lps[len-1];
        else lps[i++]=0;
    }
    int i=0,j=0,ans=-1;
    while(i<(int)t.size()) {
        if(t[i]==p[j])i++,j++;
        if(j==m) {
            ans=i-j;
            break;
        }
        if(i<(int)t.size()&&t[i]!=p[j]) {
            if(j)j=lps[j-1];
            else i++;
        }
    }
    delete[]lps;
    return ans;
}
// -------------------- Small recursion and backtracking demonstrations --------------------
long long factorial(int n) {
    return n<=1?1:n*factorial(n-1);
}
void subsetDemoRec(const int a[],int n,int i,int sum) {
    if(i==n) {
        cout<<sum<<" ";
        return;
    }
    subsetDemoRec(a,n,i+1,sum);
    subsetDemoRec(a,n,i+1,sum+a[i]);
}
void recursionBacktrackingDemo() {
    cout<<"Factorial(5) using recursion = "<<factorial(5)<<"\nSubset sums of {1,2,3}: ";
    int a[]= {
        1,2,3
    };
    subsetDemoRec(a,3,0,0);
    cout<<"\n";
}
// -------------------- Application controller --------------------
class GSRMS {
    CitizenList citizens;
    RequestList requests;
    HistoryStack history;
    RequestQueue fifo;
    CircularQueue circular;
    LinkedPriorityQueue lpq;
    MaxHeap heap;
    BST bst;
    AVLTree avl;
    TwoThreeTree multi;
    HashTable hash;
    Graph graph;
    int nextCitizen=1001,nextRequest=5001;
    void indexRequest(const Request &request) {
        bst.insert(request.id);
        avl.insert(request.id);
        multi.insert(request.id);
        hash.insert(request.id);
        fifo.enqueue(request.id);
        circular.enqueue(request.id);
        lpq.push(request.id, request.priority);
        heap.push(request.id, 5 - request.priority);
    }
    void registerCitizen() {
        Citizen c;
        c.name = readLine("Citizen name: ");
        if (c.name.find_first_not_of(" \t") == string::npos) {
            cout << "Name cannot be empty.\n";
            return;
        }
        c.phone = readLine("Phone: ");
        c.address = readLine("Address: ");
        c.id = nextCitizen++;
        if (!citizens.add(c)) {
            cout << "Could not register citizen because the ID already exists.\n";
            --nextCitizen;
            return;
        }
        cout << "Citizen registered. ID = " << c.id << "\n";
    }
    void submitRequest() {
        int citizenId = readInt("Citizen ID: ", 1, 1000000000);
        if (!citizens.find(citizenId)) {
            cout << "Citizen not found. Register the citizen first.\n";
            return;
        }
        cout << "Categories: 1. Road  2. Water  3. Sanitation  4. Streetlights  5. Civil Registration\n";
        int choice = readInt("Choose category: ", 1, 5);
        const string categories[] = {
            "Road Maintenance", "Water Supply", "Sanitation",
            "Streetlights", "Civil Registration"
        };
        const string departments[] = {
            "Road Department", "Water Department", "Sanitation Department",
            "Electrical Department", "Civil Registration Office"
        };
        Request request;
        request.id = nextRequest;
        request.citizenId = citizenId;
        request.category = categories[choice - 1];
        request.department = departments[choice - 1];
        request.description = readLine("Complaint description: ");
        if (request.description.empty()) request.description = "No description provided";
        request.priority = readInt("Priority (1 Critical, 2 High, 3 Medium, 4 Low): ", 1, 4);
        request.status = "Pending";
        request.submitted = nowText();
        if (!requests.add(request)) {
            cout << "Could not submit request: duplicate request ID.\n";
            return;
        }
        ++nextRequest;
        indexRequest(request);
        cout << "Request submitted successfully. Request ID = " << request.id << "\n";
    }
    void updateStatus() {
        int id=readInt("Request ID: ",1,1000000000);
        Request*r=requests.find(id);
        if(!r) {
            cout<<"Request not found.\n";
            return;
        }
        cout<<"1 Pending  2 In Progress  3 Resolved  4 Rejected\n";
        int c=readInt("New status: ",1,4);
        string s[]= {
            "Pending","In Progress","Resolved","Rejected"
        };
        history.push(id,r->status,s[c-1]);
        {
            ofstream log("history.txt",ios::app);
            if(log)log<<id<<'|'<<cleanField(r->status)<<'|'<<cleanField(s[c-1])<<'|'<<nowText()<<"\n";
        }
        r->status=s[c-1];
        cout<<"Status updated.\n";
    }
    void undoStatus() {
        int id;
        string oldStatus, newStatus;
        if (!history.pop(id, oldStatus, newStatus)) {
            cout << "Nothing to undo.\n";
            return;
        }
        Request *request = requests.find(id);
        if (!request) {
            cout << "Request no longer exists.\n";
            return;
        }
        request->status = oldStatus;
        ofstream log("history.txt", ios::app);
        if (log) log << id << '|' << cleanField(newStatus) << '|'
        << cleanField(oldStatus) << '|' << nowText() << "|UNDO\n";
        cout << "Undo successful: request #" << id
        << " restored to " << oldStatus << ".\n";
    }
    void searchMenu() {
        int id=readInt("Request ID to search: ",1,1000000000);
        int n;
        Request*a=requests.toArray(n);
        if(!n) {
            cout<<"No requests.\n";
            delete[]a;
            return;
        }
        cout<<"Search method: 1 Linear  2 Binary  3 Interpolation  4 BST  5 AVL  6 Hash Table\n";
        int c=readInt("Method: ",1,6);
        int pos=-1;
        if(c==1)pos=linearSearch(a,n,id);
        else if(c>=2&&c<=3) {
            // make a sorted copy by ID
            insertionSort(a,n,1);
            pos=(c==2?binarySearchReq(a,n,id):interpolationSearch(a,n,id));
        }
        else {
            bool found=c==4?bst.search(id):(c==5?avl.search(id):hash.search(id));
            cout<<(found?"Record ID found in selected index.\n":"Record ID not found.\n");
            delete[]a;
            return;
        }
        if(pos>=0)printRequest(a[pos]);
        else cout<<"Request not found.\n";
        delete[]a;
    }
    void sortMenu() {
        int n;
        Request*a=requests.toArray(n);
        if(n<2) {
            cout<<"Need at least two requests.\n";
            delete[]a;
            return;
        }
        cout<<"Sort by: 1 Request ID  2 Priority  3 Citizen ID\n";
        int f=readInt("Key: ",1,3);
        cout<<"Sorting method: 1 Bubble  2 Insertion  3 Selection  4 Comb  5 Shell  6 Merge  7 Quick  8 Counting  9 Radix  10 Bucket\n";
        int c=readInt("Algorithm: ",1,10);
        switch(c) {
            case 1:bubbleSort(a,n,f);
            break;
            case 2:insertionSort(a,n,f);
            break;
            case 3:selectionSort(a,n,f);
            break;
            case 4:combSort(a,n,f);
            break;
            case 5:shellSort(a,n,f);
            break;
            case 6:mergeSort(a,n,f);
            break;
            case 7:quickSort(a,n,f);
            break;
            case 8:countingSort(a,n,f);
            break;
            case 9:radixSort(a,n,f);
            break;
            case 10:bucketSort(a,n,f);
            break;
        }
        cout<<"Sorted requests (temporary copy):\n";
        showSorted(a,n);
        delete[]a;
    }
    void stringSearchMenu() {
        string p=readLine("Enter complaint keyword: ");
        if(p.empty()) {
            cout<<"Keyword cannot be empty.\n";
            return;
        }
        int n;
        Request*a=requests.toArray(n);
        cout<<"Text search method: 1 Brute Force  2 Rabin-Karp  3 Boyer-Moore  4 KMP\n";
        int c=readInt("Choose: ",1,4);
        int hits=0;
        for(int i=0;i<n;i++) {
            string text=lowerText(a[i].description),pat=lowerText(p);
            int pos=c==1?bruteForce(text,pat):(c==2?rabinKarp(text,pat):(c==3?boyerMoore(text,pat):kmpSearch(text,pat)));
            if(pos>=0) {
                printRequest(a[i]);
                hits++;
            }
        }
        cout<<"Matching requests: "<<hits<<"\n";
        delete[]a;
    }
    void priorityMenu() {
        cout<<"1 Display linked-list priority queue 2 Process highest priority (linked list) 3 Display heap 4 Process highest score (heap)\n";
        int c=readInt("Choose: ",1,4);
        int id;
        if(c==1)lpq.display();
        else if(c==2) {
            if(lpq.pop(id))cout<<"Next urgent request: #"<<id<<"\n";
            else cout<<"Queue empty.\n";
        }
        else if(c==3)heap.display();
        else {
            if(heap.pop(id))cout<<"Heap selected request: #"<<id<<"\n";
            else cout<<"Heap empty.\n";
        }
    }
    void queueMenu() {
        cout<<"1 Display FIFO queue 2 Dequeue FIFO 3 Display circular queue 4 Dequeue circular queue\n";
        int c=readInt("Choose: ",1,4),id;
        if(c==1)fifo.display();
        else if(c==2) {
            if(fifo.dequeue(id))cout<<"Dequeued request #"<<id<<"\n";
            else cout<<"Queue empty.\n";
        }
        else if(c==3)circular.display();
        else {
            if(circular.dequeue(id))cout<<"Dequeued request #"<<id<<"\n";
            else cout<<"Queue empty.\n";
        }
    }
    void treeHashMenu() {
        cout<<"1 BST 2 AVL 3 Multi-way tree 4 Hash table\n";
        int c=readInt("Choose: ",1,4);
        if(c==1) {
            cout<<"BST inorder: ";
            bst.display();
        }
        else if(c==2) {
            cout<<"AVL inorder: ";
            avl.display();
        }
        else if(c==3) {
            cout<<"2-3-4 B-tree traversal: ";
            multi.display();
        }
        else hash.display();
    }
    void graphMenu() {
        cout<<"1 Show graph 2 BFS 3 DFS 4 Dijkstra 5 Minimum Spanning Tree (Prim) 6 Topological Sort\n";
        int c=readInt("Choose: ",1,6);
        if(c==1)graph.show();
        else {
            int s=0;
            if(c>=2&&c<=4) {
                cout<<"Start department: 0 Municipal, 1 Water, 2 Road, 3 Sanitation, 4 Streetlights\n";
                s=readInt("Index: ",0,4);
            }
            if(c==2)graph.bfs(s);
            else if(c==3)graph.dfs(s);
            else if(c==4)graph.dijkstra(s);
            else if(c==5)graph.prim();
            else graph.topo();
        }
    }
    void reports() {
        int n;
        Request*a=requests.toArray(n);
        int pending=0,progress=0,resolved=0,rejected=0,priority[5]= {
        };
        for(int i=0;i<n;i++) {
            if(a[i].status=="Pending")pending++;
            else if(a[i].status=="In Progress")progress++;
            else if(a[i].status=="Resolved")resolved++;
            else if(a[i].status=="Rejected")rejected++;
            priority[a[i].priority]++;
        }
        cout << "\n===== GSRMS REPORT =====\n"
             << "Total citizens: " << citizens.count() << "\n"
             << "Total requests: " << n << "\n"
             << "Pending: " << pending << "\n"
             << "In Progress: " << progress << "\n"
             << "Resolved: " << resolved << "\n"
             << "Rejected: " << rejected << "\n"
             << "Priority distribution:\n";
        for(int i=1;i<=4;i++)cout<<priorityName(i)<<": "<<priority[i]<<"\n";
        delete[]a;
    }
    public:

bool registerCitizenGUI(string name, string phone, string address, string &message) {
    if (name.find_first_not_of(" \t") == string::npos) {
        message = "Citizen name cannot be empty.";
        return false;
    }

    Citizen c;
    c.id = nextCitizen++;
    c.name = name;
    c.phone = phone;
    c.address = address;

    if (!citizens.add(c)) {
        --nextCitizen;
        message = "Citizen registration failed.";
        return false;
    }

    message = "Citizen registered successfully. ID: " + to_string(c.id);
    return true;
}

bool submitRequestGUI(int citizenId, int category, string description,
                      int priority, string &message) {
    if (!citizens.find(citizenId)) {
        message = "Citizen not found. Register citizen first.";
        return false;
    }

    if (category < 1 || category > 5 || priority < 1 || priority > 4) {
        message = "Invalid category or priority.";
        return false;
    }

    const string categories[] = {
        "Road Maintenance", "Water Supply", "Sanitation",
        "Streetlights", "Civil Registration"
    };

    const string departments[] = {
        "Road Department", "Water Department",
        "Sanitation Department", "Electrical Department",
        "Civil Registration Office"
    };

    Request r;
    r.id = nextRequest;
    r.citizenId = citizenId;
    r.category = categories[category - 1];
    r.department = departments[category - 1];
    r.description = description.empty() ? "No description provided" : description;
    r.priority = priority;
    r.status = "Pending";
    r.submitted = nowText();

    if (!requests.add(r)) {
        message = "Request submission failed.";
        return false;
    }

    ++nextRequest;
    indexRequest(r);

    message = "Request submitted successfully. ID: " + to_string(r.id);
    return true;
}

bool updateStatusGUI(int id, int choice, string &message) {
    Request *r = requests.find(id);

    if (!r) {
        message = "Request not found.";
        return false;
    }

    if (choice < 1 || choice > 4) {
        message = "Invalid status.";
        return false;
    }

    const string statuses[] = {
        "Pending", "In Progress", "Resolved", "Rejected"
    };

    history.push(id, r->status, statuses[choice - 1]);

    ofstream log("history.txt", ios::app);
    if (log) {
        log << id << '|' << cleanField(r->status) << '|'
            << cleanField(statuses[choice - 1]) << '|'
            << nowText() << "\n";
    }

    r->status = statuses[choice - 1];
    message = "Request status updated successfully.";
    return true;
}

string citizensTextGUI() {
    ostringstream out;
    streambuf *old = cout.rdbuf(out.rdbuf());
    citizens.display();
    cout.rdbuf(old);
    return out.str();
}

string requestsTextGUI() {
    ostringstream out;
    streambuf *old = cout.rdbuf(out.rdbuf());
    requests.display();
    cout.rdbuf(old);
    return out.str();
}

string reportTextGUI() {
    ostringstream out;
    streambuf *old = cout.rdbuf(out.rdbuf());
    reports();
    cout.rdbuf(old);
    return out.str();
}

string searchRequestGUI(int id) {
    ostringstream out;
    const Request *r = requests.find(id);

    if (!r) return "Request not found.";

    streambuf *old = cout.rdbuf(out.rdbuf());
    printRequest(*r);
    cout.rdbuf(old);

    return out.str();
}

void undoGUI() {
    undoStatus();
}
    void saveData() {
        ofstream citizenFile("citizens.txt");
        ofstream requestFile("requests.txt");
        if (!citizenFile || !requestFile) {
            cout << "Could not open data files for writing.\n";
            return;
        }
        citizens.save(citizenFile);
        requests.save(requestFile);
        citizenFile.close();
        requestFile.close();
        if (!citizenFile || !requestFile) {
            cout << "An error occurred while writing the data files.\n";
            return;
        }
        cout << "Data saved successfully in citizens.txt and requests.txt.\n";
    }
    void loadData() {
        ifstream citizenFile("citizens.txt");
        ifstream requestFile("requests.txt");
        if (!citizenFile && !requestFile) {
            cout << "No saved data files found. Save data first or create records.\n";
            return;
        }
        int citizensLoaded = 0;
        int requestsLoaded = 0;
        string line;
        while (getline(citizenFile, line)) {
            if (citizens.loadLine(line)) ++citizensLoaded;
            stringstream parser(line);
            string idText;
            if (getline(parser, idText, '|')) {
                try {
                    size_t used = 0;
                    int id = safeAtoi(idText, &used);
                    if (used == idText.size() && id >= nextCitizen) nextCitizen = id + 1;
                }
                catch (...) {
                    // Ignore malformed ID; loadLine already rejects malformed records.
                }
            }
        }
        while (getline(requestFile, line)) {
            if (requests.loadLine(line)) {
                ++requestsLoaded;
                stringstream parser(line);
                string idText;
                if (getline(parser, idText, '|')) {
                    try {
                        size_t used = 0;
                        int id = safeAtoi(idText, &used);
                        if (used == idText.size() && id >= nextRequest) nextRequest = id + 1;
                    }
                    catch (...) {
                        // Ignore malformed ID.
                    }
                }
                // Rebuild every secondary index and processing structure for new records.
                // This also prevents loaded requests from being invisible to these modules.
                int id = 0;
                parser.clear();
                parser.str(line);
                if (getline(parser, idText, '|')) {
                    try {
                        id = safeAtoi(idText);
                    }
                    catch (...) {
                        id = 0;
                    }
                }
                const Request *loaded = requests.find(id);
                if (loaded) indexRequest(*loaded);
            }
        }
        cout << "Data loading completed. New citizens loaded: " << citizensLoaded
        << ", new requests loaded: " << requestsLoaded << ".\n";
        cout << "Duplicate or invalid records were skipped.\n";
    }
    void run() {
        while(true) {
            cout << "\n========== GSRMS MAIN MENU ==========\n"
                 << "1. Register a Citizen\n"
                 << "2. Submit a Service Request\n"
                 << "3. View Registered Citizens\n"
                 << "4. View All Service Requests\n"
                 << "5. Update Request Status\n"
                 << "6. Undo Last Status Change\n"
                 << "7. Find a Service Request\n"
                 << "8. Sort Service Requests\n"
                 << "9. Search Words in Complaints\n"
                 << "10. Manage Urgent Requests (Priority Queues)\n"
                 << "11. Manage Waiting Requests (Queues)\n"
                 << "12. Find Requests Using Tree and Hash Indexes\n"
                 << "13. Explore Department Network (Graph)\n"
                 << "14. View Request History\n"
                 << "15. Generate Summary Report\n"
                 << "16. Save Records\n"
                 << "17. Load Saved Records\n"
                 << "18. Run Recursive and Backtracking Demonstrations\n"
                 << "0. Exit\n";
            int c=readInt("Select an option: ",0,18);
            switch(c) {
                case 1:registerCitizen();
                break;
                case 2:submitRequest();
                break;
                case 3:citizens.display();
                break;
                case 4:requests.display();
                break;
                case 5:updateStatus();
                break;
                case 6:undoStatus();
                break;
                case 7:searchMenu();
                break;
                case 8:sortMenu();
                break;
                case 9:stringSearchMenu();
                break;
                case 10:priorityMenu();
                break;
                case 11:queueMenu();
                break;
                case 12:treeHashMenu();
                break;
                case 13:graphMenu();
                break;
                case 14: {
                    history.display();
                    ifstream hf("history.txt");
                    string line;
                    cout<<"\nSaved history log:\n";
                    if(!hf)cout<<"No saved history file yet.\n";
                    while(getline(hf,line))cout<<line<<"\n";
                    break;
                }
                case 15:reports();
                break;
                case 16:saveData();
                break;
                case 17:loadData();
                break;
                case 18:recursionBacktrackingDemo();
                break;
                case 0:cout<<"Save before exiting if you want to keep changes. Goodbye!\n";
                return;
            }
        }
    }
};
