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
	Node* CopyTree(Node* ptr);

public:
	BinarySearchTree();
	BinarySearchTree(int* mas, int k = 1);
	BinarySearchTree(const BinarySearchTree& tree);
	BinarySearchTree(BinarySearchTree&& tree) noexcept;

	virtual ~BinarySearchTree();

	BinarySearchTree& operator= (const BinarySearchTree& x);
	BinarySearchTree& operator= (BinarySearchTree&& x) noexcept;

	Node* FindNode(int key);
	void InsertNode(int key);
	void EraseNode(int key);
	int FindMin();
	int FindMax();
	void RoundWidth();
	void RoundHeight();
};



