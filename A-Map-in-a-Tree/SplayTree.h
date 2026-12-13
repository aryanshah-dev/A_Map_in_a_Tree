
#ifndef SPLAYTREE_H
#define SPLAYTREE_H

template <typename T>
class SplayTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node* parent;

        Node(T value) {
            data = value;
            left = nullptr;
            right = nullptr;
            parent = nullptr;
        }
    };

    Node* root;

    void rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;

        if (y->left != nullptr) {
            y->left->parent = x;
        }

        y->parent = x->parent;

        if (x->parent == nullptr) {
            root = y;
        }
        else if (x == x->parent->left) {
            x->parent->left = y;
        }
        else {
            x->parent->right = y;
        }

        y->left = x;
        x->parent = y;
    }

    void rotateRight(Node* x) {
        Node* y = x->left;
        x->left = y->right;

        if (y->right != nullptr) {
            y->right->parent = x;
        }

        y->parent = x->parent;

        if (x->parent == nullptr) {
            root = y;
        }
        else if (x == x->parent->left) {
            x->parent->left = y;
        }
        else {
            x->parent->right = y;
        }

        y->right = x;
        x->parent = y;
    }

    void splay(Node* x) {
        while (x->parent != nullptr) {
            if (x->parent->parent == nullptr) {
                if (x == x->parent->left) {
                    rotateRight(x->parent);
                }
                else {
                    rotateLeft(x->parent);
                }
            }
            else if (x == x->parent->left &&
                     x->parent == x->parent->parent->left) {
                rotateRight(x->parent->parent);
                rotateRight(x->parent);
            }
            else if (x == x->parent->right &&
                     x->parent == x->parent->parent->right) {
                rotateLeft(x->parent->parent);
                rotateLeft(x->parent);
            }
            else if (x == x->parent->right &&
                     x->parent == x->parent->parent->left) {
                rotateLeft(x->parent);
                rotateRight(x->parent);
            }
            else {
                rotateRight(x->parent);
                rotateLeft(x->parent);
            }
        }
    }

    void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    SplayTree() {
        root = nullptr;
    }

    ~SplayTree() {
        destroy(root);
    }

    SplayTree(const SplayTree&) = delete;
    SplayTree& operator=(const SplayTree&) = delete;

    void insert(T value) {
        Node* current = root;
        Node* parent = nullptr;

        while (current != nullptr) {
            parent = current;

            if (value < current->data) {
                current = current->left;
            }
            else if (value > current->data) {
                current = current->right;
            }
            else {
                current->data = value;
                splay(current);
                return;
            }
        }

        Node* newNode = new Node(value);
        newNode->parent = parent;

        if (parent == nullptr) {
            root = newNode;
        }
        else if (value < parent->data) {
            parent->left = newNode;
        }
        else {
            parent->right = newNode;
        }

        splay(newNode);
    }

    T* find(const T& value) {
        Node* current = root;
        Node* last = nullptr;

        while (current != nullptr) {
            last = current;

            if (value == current->data) {
                splay(current);
                return &root->data;
            }
            else if (value < current->data) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }

        if (last != nullptr) {
            splay(last);
        }

        return nullptr;
    }

    bool remove(const T& value) {
        T* found = find(value);

        if (found == nullptr || !(*found == value)) {
            return false;
        }

        Node* oldRoot = root;
        Node* leftSubtree = root->left;
        Node* rightSubtree = root->right;

        if (leftSubtree != nullptr) {
            leftSubtree->parent = nullptr;
        }

        if (rightSubtree != nullptr) {
            rightSubtree->parent = nullptr;
        }

        delete oldRoot;

        if (leftSubtree == nullptr) {
            root = rightSubtree;
        }
        else {
            root = leftSubtree;

            Node* maximum = root;

            while (maximum->right != nullptr) {
                maximum = maximum->right;
            }

            splay(maximum);

            root->right = rightSubtree;

            if (rightSubtree != nullptr) {
                rightSubtree->parent = root;
            }
        }

        return true;
    }
};

#endif
