#include <bits/stdc++.h>
using namespace std;

template<typename T>
class MyList {
    struct Node {
        T val;
        Node* prev;
        Node* next;
        Node(const T& v): val(v), prev(nullptr), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int n;

    Node* node_at(int index) const {
        if (index < 0 || index >= n) return nullptr;
        if (index < n/2) {
            Node* cur = head;
            for (int i=0;i<index;i++) cur = cur->next;
            return cur;
        } else {
            Node* cur = tail;
            for (int i=n-1;i>index;i--) cur = cur->prev;
            return cur;
        }
    }
public:
    MyList(): head(nullptr), tail(nullptr), n(0) {}
    MyList(MyList&& obj) noexcept: head(obj.head), tail(obj.tail), n(obj.n) {
        obj.head = obj.tail = nullptr;
        obj.n = 0;
    }
    MyList(const MyList& obj): head(nullptr), tail(nullptr), n(0) {
        for (Node* cur = obj.head; cur; cur = cur->next) push_back(cur->val);
    }
    MyList& operator=(const MyList& other){
        if (this == &other) return *this;
        clear();
        for (Node* cur = other.head; cur; cur = cur->next) push_back(cur->val);
        return *this;
    }
    MyList& operator=(MyList&& other) noexcept{
        if (this == &other) return *this;
        clear();
        head = other.head; tail = other.tail; n = other.n;
        other.head = other.tail = nullptr; other.n = 0;
        return *this;
    }
    ~MyList(){ clear(); }

    void push_back(const T& value){
        Node* nn = new Node(value);
        if (!tail){ head = tail = nn; }
        else { tail->next = nn; nn->prev = tail; tail = nn; }
        ++n;
    }
    void pop_back(){
        if (!tail) return;
        Node* t = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        delete t; --n;
    }
    void push_front(const T& value){
        Node* nn = new Node(value);
        if (!head){ head = tail = nn; }
        else { nn->next = head; head->prev = nn; head = nn; }
        ++n;
    }
    void pop_front(){
        if (!head) return;
        Node* h = head;
        head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        delete h; --n;
    }
    T& front() const { return const_cast<T&>(head->val); }
    T& back() const { return const_cast<T&>(tail->val); }

    void insert(int index, const T& value){
        if (index < 0 || index > n){ return; }
        if (index == 0){ push_front(value); return; }
        if (index == n){ push_back(value); return; }
        Node* nx = node_at(index);
        if (!nx){ return; }
        Node* pr = nx->prev;
        Node* nn = new Node(value);
        nn->prev = pr; nn->next = nx;
        pr->next = nn; nx->prev = nn;
        ++n;
    }
    void erase(int index){
        if (index < 0 || index >= n){ return; }
        if (index == 0){ pop_front(); return; }
        if (index == n-1){ pop_back(); return; }
        Node* nd = node_at(index);
        if (!nd) return;
        Node* pr = nd->prev;
        Node* nx = nd->next;
        pr->next = nx; nx->prev = pr;
        delete nd; --n;
    }
    int size() const { return n; }
    bool empty() const { return n==0; }
    void clear(){
        Node* cur = head;
        while(cur){ Node* nx = cur->next; delete cur; cur = nx; }
        head = tail = nullptr; n = 0;
    }

    void link(const MyList& obj){
        for (Node* cur = obj.head; cur; cur = cur->next) push_back(cur->val);
    }
    MyList cut(int index){
        MyList second;
        if (index <= 0){
            // move all to second
            second = std::move(*this);
            return second;
        }
        if (index >= n){
            return second; // empty
        }
        Node* splitNode = node_at(index); // first node of second part
        // second takes nodes from splitNode to tail
        second.head = splitNode;
        second.tail = tail;
        // fix prev pointers
        second.head->prev = nullptr;
        // size of second = n - index
        int count = 0; for(Node* cur = second.head; cur; cur = cur->next) ++count;
        second.n = count;
        // current list ends before splitNode
        tail = splitNode->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        n = n - second.n;
        return second;
    }

    // Helpers for iteration in main
    vector<T> to_vector() const {
        vector<T> out; out.reserve(n);
        for (Node* cur = head; cur; cur = cur->next) out.push_back(cur->val);
        return out;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<MyList<long long>> lists;
    lists.reserve(64);
    unordered_map<string,int> cmdArity;

    string cmd;
    if (cin.peek() == EOF) return 0;

    auto valid_id = [&](int id)->bool{ return id >= 0 && id < (int)lists.size(); };

    while (cin >> cmd){
        if (cmd == "new"){
            lists.emplace_back();
            cout << (int)lists.size()-1 << "\n";
        } else if (cmd == "push_back"){
            int id; long long x; if (!(cin>>id>>x)) break; if (!valid_id(id)) continue; lists[id].push_back(x);
        } else if (cmd == "push_front"){
            int id; long long x; if (!(cin>>id>>x)) break; if (!valid_id(id)) continue; lists[id].push_front(x);
        } else if (cmd == "pop_back"){
            int id; if (!(cin>>id)) break; if (!valid_id(id)) continue; lists[id].pop_back();
        } else if (cmd == "pop_front"){
            int id; if (!(cin>>id)) break; if (!valid_id(id)) continue; lists[id].pop_front();
        } else if (cmd == "front"){
            int id; if (!(cin>>id)) break; if (!valid_id(id) || lists[id].empty()) { cout << "ERROR\n"; continue; } cout << lists[id].front() << "\n";
        } else if (cmd == "back"){
            int id; if (!(cin>>id)) break; if (!valid_id(id) || lists[id].empty()) { cout << "ERROR\n"; continue; } cout << lists[id].back() << "\n";
        } else if (cmd == "insert"){
            int id; long long idx, x; if (!(cin>>id>>idx>>x)) break; if (!valid_id(id)) continue; lists[id].insert((int)idx, x);
        } else if (cmd == "erase"){
            int id; long long idx; if (!(cin>>id>>idx)) break; if (!valid_id(id)) continue; lists[id].erase((int)idx);
        } else if (cmd == "size"){
            int id; if (!(cin>>id)) break; if (!valid_id(id)) { cout << 0 << "\n"; continue; } cout << lists[id].size() << "\n";
        } else if (cmd == "empty"){
            int id; if (!(cin>>id)) break; if (!valid_id(id)) { cout << 1 << "\n"; continue; } cout << (lists[id].empty()?1:0) << "\n";
        } else if (cmd == "clear"){
            int id; if (!(cin>>id)) break; if (!valid_id(id)) continue; lists[id].clear();
        } else if (cmd == "link"){
            int a,b; if (!(cin>>a>>b)) break; if (!valid_id(a) || !valid_id(b)) continue; lists[a].link(lists[b]);
        } else if (cmd == "cut"){
            int a; long long idx; if (!(cin>>a>>idx)) break; if (!valid_id(a)) { cout << -1 << "\n"; continue; } auto second = lists[a].cut((int)idx); lists.push_back(std::move(second)); cout << (int)lists.size()-1 << "\n";
        } else if (cmd == "print"){
            int id; if (!(cin>>id)) break; if (!valid_id(id)) { cout << "\n"; continue; } auto v = lists[id].to_vector();
            for (size_t i=0;i<v.size();i++){ if (i) cout << ' '; cout << v[i]; } cout << "\n";
        } else if (cmd == "assign" || cmd == "copy"){
            int dst, src; if (!(cin>>dst>>src)) break; if (!valid_id(dst) || !valid_id(src)) continue; lists[dst] = lists[src];
        } else {
            long long maybeN;
            try{
                maybeN = stoll(cmd);
                (void)maybeN;
                continue;
            } catch (...) {
                string rest; getline(cin, rest);
            }
        }
    }

    return 0;
}
