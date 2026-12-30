#pragma once
class BinarySearchTree
{
	
	public:
	BinarySearchTree();
	BinarySearchTree(BinarySearchTree& tree);
	virtual ~BinarySearchTree();
	void FindNode(int key);
	void Insert();
	void Erase();
	void FindMin();
	void FindMax();
	void RoundWidth();
	void RoundHeight();
};

