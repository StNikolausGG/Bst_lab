#pragma once

class BinarySearchTree
{
	struct Node {
		int key;
		Node* left;
		Node* right;
		explicit Node(int k) : key(k), left(nullptr), right(nullptr) {}
	};
	Node* root = nullptr;
	void DeleteTree(Node* ptr);
	void BuildTree(Node* ptr, Node* ptr_x);

public:
	BinarySearchTree();
	BinarySearchTree(int* mas, int k = 1);
	BinarySearchTree(const BinarySearchTree& tree);
	BinarySearchTree(BinarySearchTree&& tree);

	virtual ~BinarySearchTree();
	BinarySearchTree& operator= (const BinarySearchTree& x);

	Node* FindNode(int key);
	void InsertNode(int key);
	void EraseNode(int key);
	int FindMin();
	int FindMax();
	void RoundWidth();
	void RoundHeight();
};



