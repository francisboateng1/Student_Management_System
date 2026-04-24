#include <iostream>
#include <string>
using namespace std;

// system design

// Defining the student the student data structure
// student class which stores information about each student

class Student
{
public:
    int id = (double)id;
    string name;
    string program;
    int level;
    // constructor to initialize student
    Student(int i, string n, string p, int l)
    {
        id = i;
        name = n;
        program = p;
        level = l;
    }
    // default constructor(useful for some operations)
};

/* node structure
Each node stores
-student data
-pointer to left child
-pointer to right child
*/

struct Node
{
    Student data;
    Node *left;
    Node *right;

    Node(Student s) : data(s),
                      left(nullptr), right(nullptr) {}
};

// Binary Search Tree Skelecton(BST)
// BST class
class BST
{
private:
    Node *root;

public:
    BST()
    {
        root = nullptr;
    }

    Node *searchByNameRecursive(Node *node, string name);
    Node *searchByName(string name);
    void deleteStudent(int id);
    void insert(Student s);
    Node *insertRecursive(Node *node, Student s);
    int countNodes();
    int countNodesRecursive(Node *node);

    void inorder();
    void inorderRecursive(Node *node);
    Node *search(int id);
    int treeHeight();
    int heightRecursive(Node *node);
    int countLeaves();
    int coutLeavesRecursive(Node *node);

    Node *searchRecursive(Node *node, int id);

    Node *deleteRecursive(Node *node, int id);

    Node *findMin(Node *node);
};

// public insertion function
void BST::insert(Student s)
{
    root = insertRecursive(root, s);
}
// search implementation by id
Node *BST::search(int id)
{
    return searchRecursive(root, id);
}

// implementing tree height
int BST::heightRecursive(Node *node)
{
    if (node == nullptr)
        return -1;

    int leftHeight = heightRecursive(node->left);
    int rightHeight = heightRecursive(node->right);

    if (leftHeight > rightHeight)
        return leftHeight + 1;
    else
        return rightHeight + 1;
}

// wraPPER for treeHeight
int BST::treeHeight()
{
    return heightRecursive(root);
}

// wrapper function
Node *BST::searchByName(string name)
{
    return searchByNameRecursive(root, name);
}

// implementing statistics
int BST::countNodesRecursive(Node *node)
{
    if (node == nullptr)
        return 0;
    return 1 + countNodesRecursive(node->left) + countNodesRecursive(node->right);
}

// wrapper for statistics
int BST::countNodes()
{
    return countNodesRecursive(root);
}

// leaf implementation
//  Recursive Insert
Node *BST::insertRecursive(Node *node, Student s)
{

    if (node == nullptr)
    {
        return new Node(s);
    }
    // Left side
    if (s.id < node->data.id)
    {
        node->left = insertRecursive(node->left, s);
    }
    // rIGHT SIDE
    else if (s.id > node->data.id)
    {
        node->right = insertRecursive(node->right, s);
    }
    return node;
}
// findMin(Node) implementation
Node *BST::findMin(Node *node)
{
    while (node && node->left != nullptr)
        node = node->left;
    return node;
}

// deletation implementation outside BST class
void BST::deleteStudent(int id)
{
    root = deleteRecursive(root, id);
}

// inorder Traversal (Display sorted Students) order Left >Root> Right

void BST::inorder()
{
    inorderRecursive(root);
}
// Recursive traversal
void BST::inorderRecursive(Node *node)
{
    if (node == nullptr)
        return;
    inorderRecursive(node->left);
    std::cout << "ID: " << node->data.id << endl;
    std::cout << "|NAME: " << node->data.name << endl;
    std::cout << "PROGRAM: " << node->data.program << endl;
    std::cout << "LEVEL: " << node->data.level << endl;

    BST::inorderRecursive(node->right);
}
// Search by student id

Node *BST::searchRecursive(Node *node, int id)
{
    if (node == nullptr || node->data.id == id)
        return node;

    if (id < node->data.id)
        return searchRecursive(node->left, id);

    else
        return searchRecursive(node->right, id);
}

// implementation of Recursive searcch
Node *BST::searchByNameRecursive(Node *node, string name)
{
    if (node == nullptr)
        return nullptr;

    // check current node
    if (node->data.name == name)
        return node;

    // search left subtree
    Node *leftResult = searchByNameRecursive(node->left, name);
    if (leftResult != nullptr)
        return leftResult;

    // search right subtree
    return searchByNameRecursive(node->right, name);
}
// menu layout
void showMenu()

{
    cout << "\n============ STUDENT REPORT SYSTEM ==========\n";

    cout << "\n 1. Add Student \n";
    cout << "\n 2. Display Students \n";
    cout << "\n 3. Search student By Name \n";
    cout << "\n 4. Search student By ID \n";
    cout << "\n 5.Delete Student \n";
    cout << "\n 6.Exit \n";
    cout << "\nChoose option: \n";
}

// Minimum Node (Needed for delete later)

Node *findMin(Node *node)
{

    while (node->left != nullptr)
    {
        node = node->left;
    }
    return node;
}

// Delete recursive Handles all three deletion cases

Node *BST::deleteRecursive(Node *node, int id)
{

    if (node == nullptr)
        return node;
    // search for node
    if (id < node->data.id)
        node->left = deleteRecursive(node->left, id);

    else if (id > node->data.id)
        node->right = deleteRecursive(node->right, id);

    else
    {
        // case 1 & 2: Node with one child or no child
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
        // case 3:node with two children
        Node *temp = findMin(node->right);

        // copy successor data
        node->data = temp->data;

        // Delete successor
        node->right = deleteRecursive(node->right, temp->data.id);
    }

    return node;
}

// main funtion(Test program)

int main()
{

    BST tree;
    int choice;

    do
    {
        showMenu();
        cin >> choice;

        if (choice == 1)
        {
            int id, level;
            string name, program;

            cout << "Enter ID: ";
            cin >> id;

            cin.ignore(); // clear buffer

            cout << "Enter Name: ";
            getline(cin, name);

            cout << "Enter Program: ";
            getline(cin, program);

            cout << "Enter Level: ";
            cin >> level;

            tree.insert(Student(id, name, program, level));
            cout << "\n Student Added Sucessfully! \n";
        }

        else if (choice == 2)
        {

            cout << "\n--- Student Records ----- \n ";
            tree.inorder();
        }

        else if (choice == 3)
        {
            string name;
            cout << "Enter Name To Search: ";
            cin >> name;

            Node *result = tree.searchByName(name);

            if (result)
                cout << "Found ID: " << result->data.id << endl;

            else
                cout << "Student not found \n";
        }

        else if (choice == 4)
        {
            int id;
            cout << "Enter ID to Search: ";
            cin >> id;
            Node *result = tree.search(id);

            if (result != nullptr)
            {
                cout << "\n Student Found: \n";

                cout << "ID: " << result->data.id << endl;

                cout << "NAME: " << result->data.name << endl;

                cout << "PROGRAM: " << result->data.program << endl;

                cout << "LEVEL: " << result->data.level << endl;
            }

            else

                cout << "Student Not Found. \n";
        }
        else if (choice == 5)
        {
            int id;
            std::cout << "Enter Student ID to delete: \n";
            cin >> id;
            Node *result = tree.search(id);
            if (result == nullptr)
            {
                cout << "Student not found.\n";
            }
            else
            {
                tree.deleteStudent(id);

                cout << "Student deleted Sucessfully.\n";
            }
        }

    } while (choice != 6);
    cout << "System Closed. \n";

    return 0;
}
