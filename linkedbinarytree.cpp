#include <iostream>
#include <stdexcept>
#include <queue>
#include <vector>
#include <climits>
#include <iomanip>

using namespace std;

class LinkedBinaryTree {
public:
    struct Node {
        int element;
        Node* parent;
        Node* left;
        Node* right;

        Node(int e, Node* p = nullptr, Node* l = nullptr, Node* r = nullptr)
            : element(e), parent(p), left(l), right(r) {}
    };

    class Position {
    public:
        Node* node;
        LinkedBinaryTree* container;

        Position(Node* n = nullptr, LinkedBinaryTree* c = nullptr)
            : node(n), container(c) {}

        int element() const { return node->element; }

        bool operator==(const Position& other) const { return node == other.node; }

        bool operator!=(const Position& other) const { return node != other.node; }

        bool isNull() const { return node == nullptr; }
    };

private:
    Node* _root;
    int _size;

    Node* validate(const Position& p) const {
        if (p.container != this) throw invalid_argument("p nao pertence a esta arvore");

        if (p.node == nullptr) throw invalid_argument("Posicao invalida (nula)");

        if (p.node->parent == p.node) throw invalid_argument("p nao e mais valida");

        return p.node;
    }

    Position makePosition(Node* node) {
        if (node == nullptr) return Position(nullptr, this);

        return Position(node, this);
    }

public:
    LinkedBinaryTree() : _root(nullptr), _size(0) {}

    ~LinkedBinaryTree() {
        if (_root != nullptr)
            destroySubtree(_root);
    }

    int size() const { return _size; }

    bool isEmpty() const { return _size == 0; }

    Position root() { return makePosition(_root); }

    Position parent(const Position& p) {
        Node* node = validate(p);

        return makePosition(node->parent);
    }

    Position left(const Position& p) {
        Node* node = validate(p);

        return makePosition(node->left);
    }

    Position right(const Position& p) {
        Node* node = validate(p);

        return makePosition(node->right);
    }

    int numChildren(const Position& p) {
        Node* node = validate(p);
        int count = 0;

        if (node->left != nullptr) count++;

        if (node->right != nullptr) count++;

        return count;
    }

    bool isLeaf(const Position& p) { return numChildren(p) == 0; }

    bool isRoot(const Position& p) {
        Node* node = validate(p);

        return node == _root;
    }

    Position addRoot(int e) {

        if (_root != nullptr) throw runtime_error("Raiz ja existe");

        _size = 1;
        _root = new Node(e);

        return makePosition(_root);
    }

    Position addLeft(const Position& p, int e) {
        Node* node = validate(p);

        if (node->left != nullptr) throw runtime_error("Filho esquerdo ja existe");

        _size++;
        node->left = new Node(e, node);

        return makePosition(node->left);
    }

    Position addRight(const Position& p, int e) {
        Node* node = validate(p);

        if (node->right != nullptr) throw runtime_error("Filho direito ja existe");

        _size++;
        node->right = new Node(e, node);

        return makePosition(node->right);
    }

    int replace(const Position& p, int e) {
        Node* node = validate(p);
        int old = node->element;
        node->element = e;

        return old;
    }

    int del(const Position& p) {
        Node* node = validate(p);

        if (numChildren(p) == 2) throw runtime_error("p tem dois filhos");

        Node* child = (node->left != nullptr) ? node->left : node->right;

        if (child != nullptr) child->parent = node->parent;

        if (node == _root) _root = child;
        else {
            Node* par = node->parent;

            if (node == par->left) par->left = child;

            else par->right = child;
        }

        _size--;
        int elem = node->element;
        node->parent = node;

        delete node;

        return elem;
    }

    void attach(const Position& p, LinkedBinaryTree& t1, LinkedBinaryTree& t2) {
        Node* node = validate(p);
        if (!isLeaf(p)) throw runtime_error("Posicao deve ser folha");
        _size += t1.size() + t2.size();

        if (!t1.isEmpty()) {
            t1._root->parent = node;
            node->left = t1._root;
            t1._root = nullptr;
            t1._size = 0;
        }

        if (!t2.isEmpty()) {
            t2._root->parent = node;
            node->right = t2._root;
            t2._root = nullptr;
            t2._size = 0;
        }
    }

    void preorder(vector<Position>& result) { if (!isEmpty()) subtreePreorder(root(), result); }

    void subtreePreorder(Position p, vector<Position>& result) {
        result.push_back(p);        

        if (!left(p).isNull()) subtreePreorder(left(p), result);    

        if (!right(p).isNull()) subtreePreorder(right(p), result);      
    }

    void postorder(vector<Position>& result) { if (!isEmpty()) subtreePostorder(root(), result); }

    void subtreePostorder(Position p, vector<Position>& result) {
        if (!left(p).isNull()) subtreePostorder(left(p), result);     

        if (!right(p).isNull()) subtreePostorder(right(p), result);   

        result.push_back(p);              
    }

    void inorder(vector<Position>& result) { if (!isEmpty()) subtreeInorder(root(), result); }

    void subtreeInorder(Position p, vector<Position>& result) {
        if (!left(p).isNull()) subtreeInorder(left(p), result);      

        result.push_back(p);                       

        if (!right(p).isNull()) subtreeInorder(right(p), result);     
    }

    void breadthFirst(vector<Position>& result) {
        if (isEmpty()) return;

        queue<Position> fila;
        fila.push(root());

        while (!fila.empty()) {
            Position p = fila.front();
            fila.pop();
            result.push_back(p);
            if (!left(p).isNull()) fila.push(left(p));

            if (!right(p).isNull()) fila.push(right(p));
        }
    }

    void positions(vector<Position>& result) { inorder(result); }

private:
    void destroySubtree(Node* node) {
        if (node->left) destroySubtree(node->left);

        if (node->right) destroySubtree(node->right);
        delete node;
    }
};

class TreeMap {
public:
    struct Item {
        int key;
        int value;
        Item(int k = 0, int v = 0) : key(k), value(v) {}
    };

    struct BSTNode {
        Item item;
        BSTNode* parent;
        BSTNode* left;
        BSTNode* right;

        BSTNode(Item it, BSTNode* p = nullptr, BSTNode* l = nullptr, BSTNode* r = nullptr)
            : item(it), parent(p), left(l), right(r) {}
    };

    class Position {
    public:
        BSTNode* node;

        Position(BSTNode* n = nullptr) : node(n) {}

        int key() const { return node->item.key; }
        int value() const { return node->item.value; }
        Item& element() { return node->item; }

        bool isNull() const { return node == nullptr; }

        bool operator==(const Position& other) const { return node == other.node; }
        bool operator!=(const Position& other) const { return node != other.node; }
    };

private:
    BSTNode* _root;
    int _size;

    Position subtreeSearch(Position p, int k) {
        if (k == p.key()) return p;

        else if (k < p.key()) if (p.node->left != nullptr) return subtreeSearch(Position(p.node->left), k); 
		
		else if (p.node->right != nullptr) return subtreeSearch(Position(p.node->right), k);

        return p;
    }

    Position subtreeFirstPosition(Position p) {
        Position walk = p;

        while (walk.node->left != nullptr) walk = Position(walk.node->left);

        return walk;
    }

    Position subtreeLastPosition(Position p) {
        Position walk = p;

        while (walk.node->right != nullptr) walk = Position(walk.node->right);

        return walk;
    }

public:
    TreeMap() : _root(nullptr), _size(0) {}

    ~TreeMap() {
        if (_root != nullptr)
            destroySubtree(_root);
    }

    int size() const { return _size; }
    bool isEmpty() const { return _size == 0; }

    Position root() { return Position(_root); }

    Position left(const Position& p) { return Position(p.node->left); }
    Position right(const Position& p) { return Position(p.node->right); }
    Position parent(const Position& p) { return Position(p.node->parent); }

    bool isLeaf(const Position& p) {
        return p.node->left == nullptr && p.node->right == nullptr;
    }

    Position first() {
        if (isEmpty()) return Position(nullptr);

        return subtreeFirstPosition(root());
    }

    Position last() {
        if (isEmpty()) return Position(nullptr);

        return subtreeLastPosition(root());
    }

    Position before(Position p) {
        if (p.node->left != nullptr) return subtreeLastPosition(Position(p.node->left));

        Position walk = p;
        Position above = Position(walk.node->parent);

        while (!above.isNull() && walk.node == above.node->left) {
            walk = above;
            above = Position(above.node->parent);
        }

        return above;
    }

    Position after(Position p) {
        if (p.node->right != nullptr) return subtreeFirstPosition(Position(p.node->right));
        Position walk = p;
        Position above = Position(walk.node->parent);

        while (!above.isNull() && walk.node == above.node->right) {
            walk = above;
            above = Position(above.node->parent);
        }

        return above;
    }

    Position findPosition(int k) {
        if (isEmpty()) return Position(nullptr);

        Position p = subtreeSearch(root(), k);

        return p;
    }

    pair<int,int> findMin() {
        if (isEmpty()) throw runtime_error("Mapa vazio");

        Position p = first();

        return {p.key(), p.value()};
    }

    pair<int,int> findGe(int k) {
        if (isEmpty()) throw runtime_error("Mapa vazio");

        Position p = findPosition(k);

        if (p.key() < k) p = after(p);

        if (p.isNull()) throw runtime_error("Nenhuma chave >= k");

        return {p.key(), p.value()};
    }

    vector<pair<int,int>> findRange(int start, int stop) {
        vector<pair<int,int>> result;

        if (isEmpty()) return result;

        Position p = findPosition(start);
        if (p.key() < start) p = after(p);

        while (!p.isNull() && p.key() < stop) {
            result.push_back({p.key(), p.value()});
            p = after(p);
        }

        return result;
    }

    int get(int k) {
        if (isEmpty()) throw runtime_error("Chave nao encontrada");

        Position p = subtreeSearch(root(), k);

        if (k != p.key()) throw runtime_error("Chave nao encontrada");

        return p.value();
    }

    void set(int k, int v) {
        if (isEmpty()) {
            _root = new BSTNode(Item(k, v));
            _size = 1;

            return;
        }

        Position p = subtreeSearch(root(), k);

        if (p.key() == k) {
            p.node->item.value = v;

            return;
        }

        BSTNode* newNode = new BSTNode(Item(k, v), p.node);

        if (k < p.key()) p.node->left = newNode;

        else p.node->right = newNode;

        _size++;
    }

    void deletePos(Position p) {
        if (p.node->left != nullptr && p.node->right != nullptr) {
            Position replacement = subtreeLastPosition(Position(p.node->left));
            p.node->item = replacement.node->item;
            p = replacement;
        }
		
        BSTNode* child = (p.node->left != nullptr) ? p.node->left : p.node->right;
        if (child != nullptr) child->parent = p.node->parent;
        if (p.node == _root) _root = child;

        else {
            BSTNode* par = p.node->parent;
            if (p.node == par->left)  par->left = child;
            else par->right = child;
        }

        _size--;
        delete p.node;
    }

    void del(int k) {
        if (isEmpty()) throw runtime_error("Chave nao encontrada");

        Position p = subtreeSearch(root(), k);

        if (p.key() == k) {
            deletePos(p);
            return;
        }

        throw runtime_error("Chave nao encontrada");
    }

    void iterInorder(vector<int>& keys) { if (_root != nullptr) inorderKeys(_root, keys); }

    void printInorder() {
        vector<int> keys;
        iterInorder(keys);

        for (int k : keys) cout << k << " ";

        cout << endl;
    }

    void printTree() { printSubtree(_root, "", false); }

private:
    void destroySubtree(BSTNode* node) {
        if (node->left) destroySubtree(node->left);

        if (node->right) destroySubtree(node->right);

        delete node;
    }

    void inorderKeys(BSTNode* node, vector<int>& keys) {
        if (node->left) inorderKeys(node->left, keys);

        keys.push_back(node->item.key);

        if (node->right) inorderKeys(node->right, keys);
    }

    void printSubtree(BSTNode* node, string prefix, bool isRight) {
        if (node == nullptr) return;
        cout << prefix;
        cout << (isRight ? "├── " : "└── ");
        cout << node->item.key << endl;
        printSubtree(node->right, prefix + (isRight ? "│   " : "    "), true);
        printSubtree(node->left, prefix + (isRight ? "│   " : "    "), false);
    }
};

void printOptimalBSTHelper(int** raiz, int keys[], int i, int j, string prefix, bool isRight) {
    if (i > j) return;
    int r = raiz[i][j];
    cout << prefix;
    cout << (isRight ? "├── " : "└── ");
    cout << keys[r] << endl;
    string newPrefix = prefix + (isRight ? "│   " : "    ");
    printOptimalBSTHelper(raiz, keys, r + 1, j, newPrefix, true);
    printOptimalBSTHelper(raiz, keys, i, r - 1, newPrefix, false);
}

void optimalBST(int keys[], int freq[], int n) {
    int** cost = new int*[n];
    int** raiz_table = new int*[n];
    int** soma = new int*[n];

    for (int i = 0; i < n; i++) {
        cost[i] = new int[n];
        raiz_table[i] = new int[n];
        soma[i] = new int[n];
    }

    for (int i = 0; i < n; i++) {
        cost[i][i] = freq[i];
        raiz_table[i][i] = i;
        soma[i][i] = freq[i];
    }

    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) soma[i][j] = soma[i][j-1] + freq[j];

    for (int L = 2; L <= n; L++) {
        for (int i = 0; i <= n - L; i++) {
            int j = i + L - 1;
            cost[i][j] = INT_MAX;

            for (int r = i; r <= j; r++) {
                int c = soma[i][j];
                if (r > i) c += cost[i][r-1];
                if (r < j) c += cost[r+1][j];

                if (c < cost[i][j]) {
                    cost[i][j] = c;
                    raiz_table[i][j] = r;
                }
            }
        }
    }

    cout << "Custo minimo da Arvore Binaria Otima: " << cost[0][n-1] << endl;
    cout << "Estrutura da arvore:" << endl;
    printOptimalBSTHelper(raiz_table, keys, 0, n - 1, "", false);

    cout << "\nTabela de raizes (raiz[i][j]):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (j >= i) cout << setw(4) << keys[raiz_table[i][j]];

            else cout << setw(4) << "-";
        }
        cout << endl;
    }

    for (int i = 0; i < n; i++) {
        delete[] cost[i];
        delete[] raiz_table[i];
        delete[] soma[i];
    }
    delete[] cost;
    delete[] raiz_table;
    delete[] soma;
}

struct PartitionNode {
    int key;
    PartitionNode* left;
    PartitionNode* right;

    PartitionNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

PartitionNode* buildPartitionTree(int keys[], int weight[], int lo, int hi) {
    if (lo > hi) return nullptr;
    if (lo == hi) return new PartitionNode(keys[lo]);

    int totalWeight = 0;
    for (int i = lo; i <= hi; i++) totalWeight += weight[i];

    int bestRoot = lo;
    int minDiff = INT_MAX;
    int leftSum = 0;

    for (int r = lo; r <= hi; r++) {
        int rightSum = totalWeight - leftSum - weight[r];
        int diff = abs(leftSum - rightSum);

        if (diff < minDiff) {
            minDiff = diff;
            bestRoot = r;
        }

        leftSum += weight[r];
    }

    PartitionNode* node = new PartitionNode(keys[bestRoot]);
    node->left = buildPartitionTree(keys, weight, lo, bestRoot - 1);
    node->right = buildPartitionTree(keys, weight, bestRoot + 1, hi);

    return node;
}

void printPartitionTree(PartitionNode* node, string prefix, bool isRight) {
    if (node == nullptr) return;
    cout << prefix;
    cout << (isRight ? "├── " : "└── ");
    cout << node->key << endl;
    printPartitionTree(node->right, prefix + (isRight ? "│   " : "    "), true);
    printPartitionTree(node->left, prefix + (isRight ? "│   " : "    "), false);
}

void destroyPartitionTree(PartitionNode* node) {
    if (node == nullptr) return;
    destroyPartitionTree(node->left);
    destroyPartitionTree(node->right);
    delete node;
}

int main() {
    cout << "==============================================" << endl;
    cout << "EXERCICIO 1 & 2: LinkedBinaryTree + Traversals" << endl;
    cout << "==============================================" << endl;

    LinkedBinaryTree tree;

    auto r = tree.addRoot(1);
    auto n2 = tree.addLeft(r, 2);
    auto n3 = tree.addRight(r, 3);
    auto n4 = tree.addLeft(n2, 4);
    auto n5 = tree.addRight(n2, 5);
    auto n6 = tree.addLeft(n3, 6);

    cout << "Tamanho da arvore: " << tree.size() << endl;

    vector<LinkedBinaryTree::Position> preResult;
    tree.preorder(preResult);
    cout << "Preorder:  ";
    for (auto& p : preResult) cout << p.element() << " ";
    cout << endl;

    vector<LinkedBinaryTree::Position> inResult;
    tree.inorder(inResult);
    cout << "Inorder:   ";
    for (auto& p : inResult) cout << p.element() << " ";
    cout << endl;

    vector<LinkedBinaryTree::Position> postResult;
    tree.postorder(postResult);
    cout << "Postorder: ";
    for (auto& p : postResult) cout << p.element() << " ";
    cout << endl;

    vector<LinkedBinaryTree::Position> bfResult;
    tree.breadthFirst(bfResult);
    cout << "BFS:       ";
    for (auto& p : bfResult) cout << p.element() << " ";
    cout << endl;

    cout << "\n========================================" << endl;
    cout << "EXERCICIO 3: TreeMap (BST)" << endl;
    cout << "========================================" << endl;

    TreeMap bst;
    bst.set(10, 100);
    bst.set(5, 50);
    bst.set(15, 150);
    bst.set(3, 30);
    bst.set(7, 70);
    bst.set(12, 120);
    bst.set(20, 200);

    cout << "Inorder das chaves: ";
    bst.printInorder();

    cout << "Arvore:" << endl;
    bst.printTree();

    cout << "get(7) = " << bst.get(7) << endl;
    cout << "findMin() = (" << bst.findMin().first << ", " << bst.findMin().second << ")" << endl;

    auto ge = bst.findGe(6);
    cout << "findGe(6) = (" << ge.first << ", " << ge.second << ")" << endl;

    cout << "findRange(4, 13): ";
    auto range = bst.findRange(4, 13);
    for (auto& p : range) cout << "(" << p.first << "," << p.second << ") ";
    cout << endl;

    cout << "Deletando chave 5..." << endl;
    bst.del(5);
    cout << "Inorder apos remocao: ";
    bst.printInorder();

    cout << "\n========================================" << endl;
    cout << "EXERCICIO 4: Insercoes na BST" << endl;
    cout << "(18,90,27,67,52,11,31,41,81,18,44,49,14,21,91,33,67,12,16,74,76,17,12,8,64)" << endl;
    cout << "========================================" << endl;

    TreeMap bst4;
    int valores[] = {18, 90, 27, 67, 52, 11, 31, 41, 81, 18, 44, 49, 14, 21, 91, 33, 67, 12, 16, 74, 76, 17, 12, 8, 64};
    int numValores = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < numValores; i++) {
        bst4.set(valores[i], valores[i]);
    }

    cout << "Inorder das chaves: ";
    bst4.printInorder();

    cout << "Arvore resultante:" << endl;
    bst4.printTree();

    cout << "\n========================================" << endl;
    cout << "EXERCICIO 5: Arvore Binaria Otima" << endl;
    cout << "========================================" << endl;

    int optKeys[] = {10, 20, 30, 40, 50};
    int optFreq[] = {4, 2, 6, 3, 1};
    int optN = 5;

    cout << "Chaves:       ";
    for (int i = 0; i < optN; i++) cout << optKeys[i] << " ";
    cout << endl;
    cout << "Frequencias:  ";
    for (int i = 0; i < optN; i++) cout << optFreq[i] << " ";
    cout << endl << endl;

    optimalBST(optKeys, optFreq, optN);

    cout << "\n========================================" << endl;
    cout << "EXERCICIO 6: Arvore de Partilha Otima" << endl;
    cout << "========================================" << endl;

    int partKeys[] = {10, 20, 30, 40, 50};
    int partWeight[] = {4, 2, 6, 3, 1};
    int partN = 5;

    cout << "Chaves:  ";
    for (int i = 0; i < partN; i++) cout << partKeys[i] << " ";
    cout << endl;
    cout << "Pesos:   ";
    for (int i = 0; i < partN; i++) cout << partWeight[i] << " ";
    cout << endl << endl;

    PartitionNode* partRoot = buildPartitionTree(partKeys, partWeight, 0, partN - 1);
    cout << "Arvore de Partilha Otima:" << endl;
    printPartitionTree(partRoot, "", false);
    destroyPartitionTree(partRoot);

    return 0;
}
