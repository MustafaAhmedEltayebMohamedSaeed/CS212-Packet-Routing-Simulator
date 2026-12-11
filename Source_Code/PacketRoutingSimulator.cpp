#include <iostream>
#include <string>
using namespace std;


const int stack_size = 20;
const int queue_size = 10;

const int inqueue = 0;
const int delevered = 1;
const int droped = 2;

struct neighbor {
    int id = 0;
    neighbor* next = nullptr;
};

struct router {
    int id = 0;
    string name;
    bool isUp = false;
    neighbor* nbrs = nullptr;
    router* next = nullptr;
};

struct packet {
    int id = 0;
    int source = 0;
    int dst = 0;
    int current = 0;
    int ttl = 0;
    int hops = 0;
    int status = 0;
};

struct Pnode {
    packet data;
    Pnode* left = nullptr;
    Pnode* right = nullptr;
};

struct hop {
    int packet_id = 0;
    int from = 0;
    int to = 0;
};

router* head = nullptr;
Pnode* Root = nullptr;

hop stack_array[stack_size];
int Top = -1;

int queue_array[queue_size];
int front = -1;
int rear = -1;

bool stackIsEmpty() {
    return Top == -1;
}

bool stackIsFull() {
    return Top == stack_size - 1;
}

int stackSize() {
    return Top + 1;
}

bool push(hop h) {
    if (stackIsFull())
        return false;
    Top++;
    stack_array[Top] = h;
    return true;
}

bool pop() {
    if (stackIsEmpty())
        return false;
    Top--;
    return true;
}

bool top(hop& h) {
    if (stackIsEmpty())
        return false;
    h = stack_array[Top];
    return true;
}

bool queueIsEmpty() {
    return front == -1;
}

bool queueIsFull() {
    return (rear + 1) % queue_size == front;
}

int queueSize() {
    if (queueIsEmpty())
        return 0;
    return (rear - front + queue_size) % queue_size + 1;
}

bool enqueue(int x) {
    if (queueIsFull())
        return false;
    if (queueIsEmpty()) {
        front = 0;
        rear = 0;
    } else {
        rear = (rear + 1) % queue_size;
    }
    queue_array[rear] = x;
    return true;
}

bool dequeue(int& x) {
    if (queueIsEmpty())
        return false;
    x = queue_array[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % queue_size;
    }
    return true;
}

int peek() {
    if (queueIsEmpty())
        return -1;
    return queue_array[front];
}

int getrear() {
    if (queueIsEmpty())
        return -1;
    return queue_array[rear];
}

router* findrouter(int id) {
    router* t = head;
    while (t != nullptr) {
        if (t->id == id)
            return t;
        t = t->next;
    }
    return nullptr;
}

bool removeneighbor(router* r, int id) {
    neighbor* cur = r->nbrs;
    neighbor* prev = nullptr;
    while (cur != nullptr && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr)
        return false;
    if (prev == nullptr)
        r->nbrs = cur->next;
    else
        prev->next = cur->next;
    delete cur;
    return true;
}

void clearneighbors(router* r) {
    while (r->nbrs != nullptr) {
        neighbor* t = r->nbrs;
        r->nbrs = r->nbrs->next;
        delete t;
    }
}

void deleterouter(int id) {
    router* cur = head;
    router* prev = nullptr;
    while (cur != nullptr && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr)
        return;
    if (prev == nullptr)
        head = cur->next;
    else
        prev->next = cur->next;
    clearneighbors(cur);
    delete cur;
    router* t = head;
    while (t != nullptr) {
        removeneighbor(t, id);
        t = t->next;
    }
}

void insertrouter(int id, string name, bool isUp) {
    router* n = new router;
    n->id = id;
    n->name = name;
    n->isUp = isUp;
    n->next = nullptr;
    if (head == nullptr) {
        head = n;
        return;
    }
    router* t = head;
    while (t->next != nullptr)
        t = t->next;
    t->next = n;
}

string routerName(int id) {
    router* r = findrouter(id);
    if (r == nullptr)
        return "(removed)";
    return r->name;
}

void printneighbors(router* r) {
    if (r->nbrs == nullptr) {
        cout << "-";
        return;
    }
    neighbor* t = r->nbrs;
    while (t != nullptr) {
        cout << routerName(t->id);
        if (t->next != nullptr)
            cout << ", ";
        t = t->next;
    }
}

void displayrouters() {
    if (head == nullptr) {
        cout << "  (no routers)\n";
        return;
    }
    cout << "  ID\tname\tstatus\tneighbors\n";
    router* t = head;
    while (t != nullptr) {
        cout << "  " << t->id << "    " << t->name << "    " << (t->isUp ? "UP" : "DOWN") << "    ";
        printneighbors(t);
        cout << "\n";
        t = t->next;
    }
}

void SORTROUTERS() {
    int n = 0;
    router* t = head;
    while (t != nullptr) {
        n++;
        t = t->next;
    }
    for (int i = 0; i < n - 1; i++) {
        t = head;
        for (int j = 0; j < n - i - 1; j++) {
            if (t->name > t->next->name) {
                swap(t->id, t->next->id);
                swap(t->name, t->next->name);
                swap(t->isUp, t->next->isUp);
                swap(t->nbrs, t->next->nbrs);
            }
            t = t->next;
        }
    }
}

Pnode* insertpacket(Pnode* root, packet p) {
    if (root == nullptr) {
        Pnode* n = new Pnode;
        n->data = p;
        n->left = nullptr;
        n->right = nullptr;
        return n;
    }

    if (p.id < root->data.id)
        root->left = insertpacket(root->left, p);
    else
        root->right = insertpacket(root->right, p);
    return root;
}

packet* searchpacket(Pnode* root, int id) {
    if (root == nullptr)
        return nullptr;
    if (id == root->data.id)
        return &root->data;
    if (id < root->data.id)
        return searchpacket(root->left, id);
    else
        return searchpacket(root->right, id);
}

Pnode* successor(Pnode* curr) {
    curr = curr->right;
    while (curr != nullptr && curr->left != nullptr)
        curr = curr->left;
    return curr;
}

Pnode* deletepacket(Pnode* root, int id) {
    if (root == nullptr)
        return nullptr;
    if (id < root->data.id) {
        root->left = deletepacket(root->left, id);
    } else if (id > root->data.id) {
        root->right = deletepacket(root->right, id);
    } else {
        if (root->left == nullptr) {
            Pnode* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            Pnode* temp = root->left;
            delete root;
            return temp;
        }
        Pnode* s = successor(root);
        root->data = s->data;
        root->right = deletepacket(root->right, s->data.id);
    }
    return root;
}

string pstatus(int s) {
    if (s == inqueue)
        return "inqueue";
    if (s == delevered)
        return "delevered";
    return "droped";
}

void printpacket(packet p) {
    cout << "  " << p.id << "\t" << routerName(p.source) << "\t" << routerName(p.dst) << "\t"
         << routerName(p.current) << "\t" << p.ttl << "\t" << p.hops << "\t"
         << pstatus(p.status) << "\n";
}

void inorder(Pnode* root) {
    if (root == nullptr)
        return;
    inorder(root->left);
    printpacket(root->data);
    inorder(root->right);
}

void preorder(Pnode* root) {
    if (root == nullptr)
        return;
    printpacket(root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Pnode* root) {
    if (root == nullptr)
        return;
    postorder(root->left);
    postorder(root->right);
    printpacket(root->data);
}

int readint(string prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s))
            return 0;
        int start = 0;
        if (s.size() > 0 && s[0] == '-')
            start = 1;
        bool ok = (int)s.size() > start && (int)s.size() - start <= 9;
        for (int i = start; i < (int)s.size() && ok; i++) {
            if (s[i] < '0' || s[i] > '9')
                ok = false;
        }
        if (ok) {
            int x = 0;
            for (int i = start; i < (int)s.size(); i++)
                x = x * 10 + (s[i] - '0');
            if (start == 1)
                x = -x;
            return x;
        }
        cout << "invalid input please enter a number.\n";
    }
}

string readword(string prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s))
        return "";
    string word = "";
    int i = 0;
    while (i < (int)s.size() && s[i] == ' ')
        i++;
    while (i < (int)s.size() && s[i] != ' ') {
        word += s[i];
        i++;
    }
    return word;
}

void ADDROUTER() {
    int id = readint("router id (positive): ");
    if (id <= 0) {
        cout << "error id must be positive.\n";
        return;
    }
    if (findrouter(id) != nullptr) {
        cout << "error duplicate router id.\n";
        return;
    }
    string name = readword("router name (one word): ");
    if (name.empty()) {
        cout << "error name cannot be empty.\n";
        return;
    }
    int status = readint("status (1 = UP, 0 = DOWN): ");
    if (status != 0 && status != 1) {
        cout << "error status must be 1 or 0.\n";
        return;
    }
    insertrouter(id, name, status == 1);
    cout << "router added.\n";
}

bool haspacket(Pnode* root, int rid) {
    if (root == nullptr)
        return false;
    if (root->data.status == inqueue && (root->data.current == rid || root->data.dst == rid))
        return true;
    return haspacket(root->left, rid) || haspacket(root->right, rid);
}

void REMOVEROUTER() {
    int id = readint("router id to remove: ");
    if (findrouter(id) == nullptr) {
        cout << "error router not found.\n";
        return;
    }

    if (haspacket(Root, id)) {
        cout << "error inqueue packets are at or heading to this router.\n";
        return;
    }
    deleterouter(id);
    cout << "router removed.\n";
}

void SWITCHROUTER() {
    int id = readint("router id: ");
    router* r = findrouter(id);
    if (r == nullptr) {
        cout << "error router not found.\n";
        return;
    }
    r->isUp = !r->isUp;
    cout << "router " << r->name << " is now " << (r->isUp ? "UP" : "DOWN") << "\n";
}

void SEARCHROUTER() {
    int id = readint("router id to search: ");
    router* r = findrouter(id);
    if (r == nullptr) {
        cout << "router not found.\n";
        return;
    }
    cout << "found: " << r->id << " " << r->name << " " << (r->isUp ? "UP" : "DOWN") << endl;
    cout << "neighbors: ";
    printneighbors(r);
    cout << endl;
}

bool isneighbor(router* r, int id) {
    neighbor* t = r->nbrs;
    while (t != nullptr) {
        if (t->id == id)
            return true;
        t = t->next;
    }
    return false;
}

void addneighbor(router* r, int id) {
    neighbor* n = new neighbor;
    n->id = id;
    n->next = r->nbrs;
    r->nbrs = n;
}

void ADDLINK() {
    int a = readint("first router id: ");
    int b = readint("second router id: ");
    router* ra = findrouter(a);
    router* rb = findrouter(b);
    if (ra == nullptr || rb == nullptr) {
        cout << "error router not found.\n";
        return;
    }
    if (a == b) {
        cout << "error a router cannot link to itself.\n";
        return;
    }
    if (isneighbor(ra, b) == true) {
        cout << "error routers are already neighbors.\n";
        return;
    }
    addneighbor(ra, b); addneighbor(rb, a);
    cout << "link added: " << ra->name << " and " << rb->name << ".\n";
}

void REMOVELINK() {
    int a = readint("first router id: ");
    int b = readint("second router id: ");
    router* ra = findrouter(a);
    router* rb = findrouter(b);
    if (ra == nullptr || rb == nullptr) {
        cout << "error router not found.\n";
        return;
    }
    if (!removeneighbor(ra, b)) {
        cout << "error these routers are not neighbors.\n";
        return;
    }
    removeneighbor(rb, a);
    cout << "link removed: " << ra->name << " <-> " << rb->name << "\n";
}

void CREATPACKET() {
    int id = readint("packet id (id > 0): ");
    if (id <= 0) {
        cout << "error id must be positive.\n";
        return;
    }
    if (searchpacket(Root, id) != nullptr) {
        cout << "error this packet id already exists.\n";
        return;
    }

    int source = readint("source router id: ");
    int dst = readint("destination router id: ");
    if (findrouter(source) == nullptr || findrouter(dst) == nullptr) {
        cout << "error router not found.\n";
        return;
    }
    if (source == dst) {
        cout << "error source and destination are the same.\n";
        return;
    }
    int ttl = readint("ttl : ");
    if (ttl < 1) {
        cout << "error ttl must be >= 1.\n";
        return;
    }
    if (queueIsFull()) {
        cout << "error queue is full.\n";
        return;
    }
    packet p;
    p.id = id;
    p.source = source;
    p.dst = dst;
    p.current = source;
    p.ttl = ttl;
    p.hops = 0;
    p.status = inqueue;
    Root = insertpacket(Root, p);
    enqueue(id);
    cout << "packet " << id << " inqueue at " << routerName(source) << endl;
}

int nexthop(packet* p) {
    router* cur = findrouter(p->current);
    cout << "neighbors of " << cur->name << ": ";
    printneighbors(cur);
    cout << endl;
    while (true) {
        int id = readint("next router id (0 = drop packet): ");
        if (id == 0)
            return 0;
        router* r = findrouter(id);
        if (r == nullptr)
            cout << "router not found try again.\n";
        else if (r->isUp == false)
            cout << "router is down try again.\n";
        else if (id == p->current)
            cout << "packet is already at this router try again.\n";
        else if (isneighbor(cur, id) == false)
            cout << "router is not a neighbor of " << cur->name << " try again.\n";
        else
            return id;
    }
}

void recordhop(hop h) {
    if (stackIsFull()) {
        for (int i = 1; i <= Top; i++)
            stack_array[i - 1] = stack_array[i];
        Top--;
        cout << "hop history is full (oldest hop deleted)\n";
    }
    push(h);
}

void FORWARD() {
    int id = peek();
    if (id == -1) {
        cout << "queue is empty.\n";
        return;
    }
    packet* p = searchpacket(Root, id);
    router* cur = findrouter(p->current);
    if (cur == nullptr || cur->isUp == false) {
        dequeue(id);
        enqueue(id);
        cout << "packet " << id << " is stuck at a down router (moved to the back).\n";
        return;
    }
    cout << "id\tfrom\tto\tat\tttl\thops\tstatus\n";
    printpacket(*p);
    int next = nexthop(p);
    dequeue(id);
    if (next == 0) {
        p->status = droped;
        cout << "packet " << id << " droped by user.\n";
        return;
    }
    hop h;
    h.packet_id = id;
    h.from = p->current;
    h.to = next;
    recordhop(h);
    p->current = next;
    p->ttl--;
    p->hops++;
    cout << "packet " << id << ": " << routerName(h.from) << " -> " << routerName(next)
         << " (ttl left: " << p->ttl << ")\n";
    if (p->current == p->dst) {
        p->status = delevered;
        cout << "packet " << id << " delevered.\n";
    } else if (p->ttl == 0) {
        p->status = droped;
        cout << "packet " << id << " droped because ttl expired.\n";
    } else {
        enqueue(id);
    }    
}

void rmvfromqueue(int id) {
    int n = queueSize();
    for (int i = 0; i < n; i++) {
        int x;
        dequeue(x);
        if (x != id)
            enqueue(x);
    }
}
void ROLLBACK() {
    hop h;
    if (!top(h)) {
        cout << "hop history is empty."<<endl;
        return;
    }
    packet* p = searchpacket(Root, h.packet_id);
    if (findrouter(h.from) == nullptr || findrouter(p->dst) == nullptr) {
        pop();
        cout << "router of this hop no longer exists entry discarded."<<endl;
        return;
    }
    bool landondst = (h.from == p->dst);
    if (p->status != inqueue && !landondst && queueIsFull()) {
        cout << "cannot roll back queue is full."<<endl;
        return;
    }
    pop();
    p->current = h.from;
    p->ttl++;
    p->hops--;
    if (landondst) {
        if (p->status == inqueue)
            rmvfromqueue(p->id);
        p->status = delevered;
        cout << "rolled back packet " << p->id << " returned to " << routerName(h.from)
             << "its destination delevered."<<endl;
        return;
    }
    if (p->status != inqueue) {
        p->status = inqueue;
        enqueue(p->id);
    }
    cout << "rolled back: packet " << p->id << " returned to " << routerName(h.from) << endl;
}

void SHOWHOPS() {
    if (stackIsEmpty()) {
        cout << "hop history is empty.\n";
        return;
    }
    cout << "hops (top first):\n";
    for (int i = Top; i >= 0; i--)
        cout << "packet " << stack_array[i].packet_id << ": " << routerName(stack_array[i].from)
             << " -> " << routerName(stack_array[i].to) << endl;
    cout << "size: " << stackSize() << "/" << stack_size << endl;
}

void SHOWQUEUE() {
    int f = peek(), r = getrear();
    if (f == -1) {
        cout << "queue is empty.\n";
        return;
    }
    cout << "queue:";
    for (int i = 0; i < queueSize(); i++)
        cout << " " << queue_array[(front + i) % queue_size];
    cout << "\nfront: " << f << " | rear: " << r << " | size: " << queueSize() << "/" << queue_size << endl;
}

void SEARCHPACKET() {
    int id = readint("packet id to search: ");
    packet* p = searchpacket(Root, id);
    if (p == nullptr) {
        cout << "packet not found.\n";
        return;
    }
    cout << "id\tfrom\tto\tat\tttl\thops\tstatus\n";
    printpacket(*p);
}

void removehopsof(int id) {
    int w = 0;
    for (int i = 0; i <= Top; i++) {
        if (stack_array[i].packet_id != id) {
            stack_array[w] = stack_array[i];
            w++;
        }
    }
    Top = w - 1;
}

void DELETEPACKET() {
    int id = readint("packet id to delete:");
    packet* p = searchpacket(Root, id);
    if (p == nullptr) {
        cout << "packet not found.\n";
        return;
    }
    if (p->status == inqueue) {
        cout << "error packet is still in the queue.\n";
        return;
    }
    Root = deletepacket(Root, id);
    removehopsof(id);
    cout << "packet deleted"<<endl;
}

Pnode* minnode(Pnode* root) {
    while (root != nullptr && root->left != nullptr)
        root = root->left;
    return root;
}

void DISPLAY() {
    if (Root == nullptr) {
        cout << "no packets.\n";
        return;
    }
    int c = readint("1) inorder  2) preorder  3) postorder: ");
    if (c < 1 || c > 3) {
        cout << "invalid choice.\n";
        return;
    }
    cout << "id\tfrom\tto\tat\tttl\thops\tstatus\n";
    if (c == 1)
        inorder(Root);
    else if (c == 2)
        preorder(Root);
    else
        postorder(Root);
    cout << "smallest packet id: " << minnode(Root)->data.id << endl;
}

void UPDATEPACKET() {
    int id = readint("packet id to update: ");
    packet* p = searchpacket(Root, id);
    if (p == nullptr) {
        cout << "packet not found.\n";
        return;
    }
    if (p->status != inqueue) {
        cout << "error only inqueue packets can be updated.\n";
        return;
    }
    cout << "current destination: " << routerName(p->dst) << " (id " << p->dst << ")\n";
    int nd = readint("new destination router id: ");
    if (findrouter(nd) == nullptr) {
        cout << "error router not found.\n";
        return;
    }
    if (nd == p->dst) {
        cout << "error this is already the destination.\n";
        return;
    }
    if (nd == p->current) {
        cout << "error packet is already at this router.\n";
        return;
    }
    if (nd == p->source) {
        cout << "error destination cannot be the source router.\n";
        return;
    }
    p->dst = nd;
    cout << "packet " << id << " destination changed to " << routerName(nd) << endl;
}

int packetnum(Pnode* root) {
    if (root == nullptr)
        return 0;
    return packetnum(root->left) + packetnum(root->right) +1; //the +1 is for the root
}

void SUMMARY() {
    int routers = 0;
    router* t = head;
    while (t != nullptr) {
        routers++;
        t = t->next;
    }
    int packets = packetnum(Root);
    cout << "routers (linked list): " << routers << endl;
    cout << "packets (BST)        : " << packets << endl;
    cout << "queue                : " << queueSize() << "/" << queue_size << endl;
    cout << "hop stack            : " << stackSize() << "/" << stack_size << endl;
}

void LOADDEMO() {
    string names[5] = {"A", "B", "C", "D", "E"};
    for (int i = 1; i <= 5; i++){
        if (findrouter(i) == nullptr){
            insertrouter(i, names[i - 1], true);
            }
        }
    router* a = findrouter(1);
    router* b = findrouter(2);
    router* c = findrouter(3);
    router* d = findrouter(4);
    router* e = findrouter(5);

    if (isneighbor(a, 2) == false) {
        addneighbor(a, 2);
        addneighbor(b, 1);
    }
    if (isneighbor(b, 3) == false) {
        addneighbor(b, 3);
        addneighbor(c, 2);
    }
    if (isneighbor(c, 4) == false) {
        addneighbor(c, 4);
        addneighbor(d, 3);
    }
    if (isneighbor(d, 5) == false) {    
        addneighbor(d, 5);
        addneighbor(e, 4);
    }
    if (isneighbor(a, 3) == false) {
        addneighbor(a, 3);
        addneighbor(c, 1);
    }
    if (searchpacket(Root, 101) == nullptr && !queueIsFull()) {
        packet p;
        p.id = 101;
        p.source = 1;
        p.dst = 5;
        p.current = 1;
        p.ttl = 6;
        p.hops = 0;
        p.status = inqueue;
        Root = insertpacket(Root, p);
        enqueue(101);
    }
    if (searchpacket(Root, 102) == nullptr && !queueIsFull()) {
        packet p;
        p.id = 102;
        p.source = 2;
        p.dst = 4;
        p.current = 2;
        p.ttl = 6;
        p.hops = 0;
        p.status = inqueue;
        Root = insertpacket(Root, p);
        enqueue(102);
    }
    if (searchpacket(Root, 103) == nullptr && !queueIsFull()) {
        packet p;
        p.id = 103;
        p.source = 1;
        p.dst = 3;
        p.current = 1;
        p.ttl = 1;
        p.hops = 0;
        p.status = inqueue;
        Root = insertpacket(Root, p);
        enqueue(103);
    }
    cout << "demo loaded: routers A-E (ids 1-5) links A-B B-C C-D D-E A-C " <<3<< " new packet(s) (101, 102, 103, 103 has ttl 1).\n";
}

void PRINTMENU() {
    cout << "\n+-------------------------------------------------------------+\n"
         << "|                 PACKET ROUTING SIMULATOR                    |\n"
         << "+-------------------------------------------------------------+\n"
         << "|  1. Add router                 |  10. Show hop history      |\n"
         << "|  2. Remove router              |  11. Show queue            |\n"
         << "|  3. Switch router UP/DOWN      |  12. Search packet         |\n"
         << "|  4. Display routers            |  13. Delete packet         |\n"
         << "|  5. Search router              |  14. Display packets       |\n"
         << "|  6. Sort routers by name       |  15. System summary        |\n"
         << "|  7. Create packet              |  16. Load demo data        |\n"
         << "|  8. Forward next packet        |  17. Update packet dest.   |\n"
         << "|  9. Rollback last hop          |  18. Add link (neighbors)  |\n"
         << "|                                |  19. Remove link           |\n"
         << "+-------------------------------------------------------------+\n"
         << "|                           0. Exit                           |\n"
         << "+-------------------------------------------------------------+\n";
}

void clearrouters() {
    while (head != nullptr) {
        router* t = head;
        head = head->next;
        clearneighbors(t);
        delete t;
    }
}
void clearpackets(Pnode* r) {
    if (r == nullptr)
        return;
    clearpackets(r->left);
    clearpackets(r->right);
    delete r;
}

int main() {
    int choice;
    do {
        PRINTMENU();
        choice = readint("enter choice: ");
        switch (choice) {
            case 1: ADDROUTER(); break;
            case 2: REMOVEROUTER(); break;
            case 3: SWITCHROUTER(); break;
            case 4: displayrouters(); break;
            case 5: SEARCHROUTER(); break;
            case 6: SORTROUTERS(); displayrouters(); break;
            case 7: CREATPACKET(); break;
            case 8: FORWARD(); break;
            case 9: ROLLBACK(); break;
            case 10: SHOWHOPS(); break;
            case 11: SHOWQUEUE(); break;
            case 12: SEARCHPACKET(); break;
            case 13: DELETEPACKET(); break;
            case 14: DISPLAY(); break;
            case 15: SUMMARY(); break;
            case 16: LOADDEMO(); break;
            case 17: UPDATEPACKET(); break;
            case 18: ADDLINK(); break;
            case 19: REMOVELINK(); break;
            case 0: cout << "done.\n"; break;
            default: cout << "invalid choice.\n";
        }
    } while (choice != 0);
    clearrouters();
    clearpackets(Root);
    return 0;
}