#include <iostream>

using namespace std;

struct Node
{
    int key;
    Node *left;
    Node *right;

    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BinarySearchTree
{
private:
    Node *root;

    Node *_insert(Node *node, int key)
    {
        if (node == nullptr)
        {
            return new Node(key);
        }

        if (key < node->key)
        {
            node->left = _insert(node->left, key);
        }
        else if (key > node->key)
        {
            node->right = _insert(node->right, key);
        }

        return node;
    }

    bool _search(Node *node, int key)
    {
        if (node == nullptr)
        {
            return false;
        }

        if (node->key == key)
        {
            return true;
        }

        if (key < node->key)
        {
            return _search(node->left, key);
        }
        else
        {
            return _search(node->right, key);
        }
    }

    // 특정 서브트리에서 가장 작은 노드(가장 왼쪽 노드)를 찾습니다.(삭제 연산 시 후계자를 찾을 대 사용)
    Node *_findMinNode(Node *node)
    {
        Node *current = node;
        while (current && current->left != nullptr)
        {
            current = current->left;
        }
        return current;
    }

    Node *_delete(Node *node, int key)
    {
        if (node == nullptr)
        {
            cout << key << " 노드 없음" << endl;
            return node;
        }

        if (key < node->key)
        {
            node->left = _delete(node->left, key);
        }
        else if (key > node->key)
        {
            node->right = _delete(node->right, key);
        }
        else
        {
            cout << key << " 노드 찾음" << endl;

            if (node->left == nullptr)
            {
                Node *temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr)
            {
                Node *temp = node->left;
                delete node;
                return temp;
            }

            Node *temp = _findMinNode(node->right);

            node->key = temp->key;

            node->right = _delete(node->right, temp->key);
        }
        return node;
    }

    void _inorder(Node *node)
    {
        if (node != nullptr)
        {
            _inorder(node->left);
            cout << node->key << " ";
            _inorder(node->right);
        }
    }

    void _preorder(Node *node)
    {
        if (node != nullptr)
        {
            cout << node->key << " ";
            _preorder(node->left);
            _preorder(node->right);
        }
    }

    void _postorder(Node *node)
    {
        if (node != nullptr)
        {
            _postorder(node->left);
            _postorder(node->right);
            cout << node->key << " ";
        }
    }

    // 트리의 모든 노드 메모리를 해제한다.
    void _destroyTree(Node *node)
    {
        if (node != nullptr)
        {
            _destroyTree(node->left);
            _destroyTree(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree()
    {
        cout << "트리 소멸자 호출" << endl;
        _destroyTree(root);
    }

    void insert(int key)
    {
        root = _insert(root, key);
        cout << key << " 삽입 완료" << endl;
    }

    bool search(int key)
    {
        bool found = _search(root, key);
        cout << key << (found ? " 성공" : " 실패") << endl;
        return found;
    }

    void deleteKey(int key)
    {
        cout << key << " 삭제 시도" << endl;
        root = _delete(root, key);
    }

    void inorderTraversal()
    {
        cout << "중위 순회 : ";
        _inorder(root);
        cout << endl;
    }

    void preorderTraversal()
    {
        cout << "전위 순회 : ";
        _preorder(root);
        cout << endl;
    }

    void postorderTraversal()
    {
        cout << "후위 순회 : ";
        _postorder(root);
        cout << endl;
    }
};

int main()
{
    BinarySearchTree bst;

    int keys[] = {50, 30, 20, 40, 70, 60, 80};

    cout << "=== 삽입 연산 ===" << endl;
    for (int key : keys)
    {
        bst.insert(key);
    }

    cout << "\n=== 순회 ===" << endl;
    bst.inorderTraversal();
    bst.preorderTraversal();
    bst.postorderTraversal();

    cout << "\n=== 검색 연산 ===" << endl;
    bst.search(40);
    bst.search(90);

    cout << "\n=== 삭제 연산 ===" << endl;
    bst.deleteKey(20);
    bst.inorderTraversal();

    bst.deleteKey(30);
    bst.inorderTraversal();

    bst.deleteKey(50);
    bst.inorderTraversal();

    return 0;
}