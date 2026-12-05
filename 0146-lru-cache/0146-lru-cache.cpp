class Node {
public:
    int key, val;
    Node* next;
    Node* prev;
    Node(int key = 0, int val = 0, Node* next = NULL, Node* prev = NULL)
        : key(key), val(val), next(next), prev(prev) {}
};
class LRUCache {
public:
    int cap, size;
    Node start;
    Node end;
    unordered_map<int, Node*> kton; // key to node
private:
    void insertAtFront(Node* node) {
        node->next = start.next;
        node->prev = &start;
        start.next->prev = node;
        start.next = node;
    }
    void detach(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    void deleteNode(Node* toDel) {

        // making new connections
        end.prev = toDel->prev;
        end.prev->next = &end;

        // delete logic
        kton.erase(toDel->key);
        delete toDel;
    }

public:
    LRUCache(int capacity)
        : cap(capacity), size(0), start(-1, -1, &end, nullptr),
          end(-1, -1, nullptr, &start) {}

    int get(int key) {
        auto it = kton.find(key);
        if (it == kton.end())
            return -1;

        Node* req = kton[key];

        // free the target nnode
        detach(req);

        // connect at front
        insertAtFront(req);

        return req->val;
    }

    void put(int key, int value) {
        Node* req;
        if (!kton.count(key)) {
            req = new Node(key, value);

            // enter in map
            kton[key] = req;

            // handle size of LRU
            if (size < cap) {
                size++;
            } else if (size == cap && cap > 0) {
                // node to delete
                deleteNode(end.prev);
            }
        } else {
            req = kton[key];
            req->val = value;
            // incase already at front
            if (start.next == req)
                return;

            // free the target node
            req->prev->next = req->next;
            req->next->prev = req->prev;
        }
        insertAtFront(req);
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */