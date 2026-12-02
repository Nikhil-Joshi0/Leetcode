class Node{
    public:
    int key, val;
    Node *prev, *next;

    Node(int k, int v){
        key = k;
        val = v;
        prev = next = nullptr;
    }
};
//TC = put, key o(1)
//SC = o(capacity)

class LRUCache {
public:
    map<int, Node*> mpp;
    Node *head, *tail;
    int cap;

    LRUCache(int capacity) {
        cap = capacity;
        mpp.clear();

        head = new Node(-1,-1);
        tail = new Node(-1,-1);
        head->next = tail;
        tail->prev = head;
    }


    void deleten(Node *node){
        Node* prevnode = node->prev;
        Node *nextnode = node->next;

        prevnode->next = nextnode;
        nextnode->prev = prevnode;
    }

    void insert_after_head(Node *node){
        Node *nextnode = head->next;

        head->next = node;
        node->prev = head;

        node->next = nextnode;
        nextnode->prev = node;
    }
    
    int get(int key) {
        if(mpp.find(key) == mpp.end())return -1;
        Node* node = mpp[key];
        deleten(node);
        insert_after_head(node);
        return node->val;
    }
    
    void put(int key, int value) {
        if(mpp.find(key) != mpp.end()){
            Node *node = mpp[key];
            node->val = value;
            deleten(node);
            insert_after_head(node);
        }
        else{
            if(mpp.size() == cap){
                Node *node = tail->prev;
                mpp.erase(node->key);
                deleten(node);
            }
            Node *node = new Node(key, value);
            mpp[key] = node;
            insert_after_head(node);
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */