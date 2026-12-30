#include "BinarySearchTree.h"

BinarySearchTree::BinarySearchTree() {
	root = nullptr;
}

BinarySearchTree::BinarySearchTree(int* mas, int size) {
	if (!mas) {
		root = nullptr;
		return;
	}
	if (size <= 0) size = 1;
	for (int i = 0; i < size; i++) {
		InsertNode(mas[i]);
	}
}

BinarySearchTree::BinarySearchTree(const BinarySearchTree& x) {
	Node* ptr = root;
	Node* ptr_x = x.root;
	ptr = new Node(ptr_x->key);
	if (ptr_x->left) {
		ptr->left = new Node(ptr_x->left->key);
		BuildTree(ptr->left, ptr_x->left);
	}
	if (ptr_x->right) {
		ptr->right = new Node(ptr_x->right->key);
		BuildTree(ptr->right, ptr);
	}
}

void BinarySearchTree::BuildTree(Node* ptr, Node* ptr_x) {
	if (ptr_x->left) {
		ptr->left = new Node(ptr_x->left->key);
		BuildTree(ptr->left, ptr_x->left);
	}
	if (ptr_x->right) {
		ptr->right = new Node(ptr_x->right->key);
		BuildTree(ptr->right, ptr);
	}
}

BinarySearchTree::~BinarySearchTree() {
	if (!root) return;
	if (root->left) DeleteTree(root->left);
	if (root->right) DeleteTree(root->left);
	delete root;
	root = nullptr;
}

void BinarySearchTree::DeleteTree(Node* root) {
	if (root->left) DeleteTree(root->left);
	if (root->right) DeleteTree(root->right);
	delete root;
}

BinarySearchTree::Node* BinarySearchTree::FindNode(int key) {
	if (!root) return nullptr;
	Node* ptr = this->root;
	while (ptr != nullptr) {
		if (key == ptr->key) return ptr;
		if (key <= ptr->key) {
			ptr = ptr->left;
		}
		else {
			ptr = ptr->right;
		}
	}
	return nullptr;
}

void BinarySearchTree::InsertNode(int key) {
	if (!root) {
		root = new Node(key);
		return;
	}
	Node* ptr = this->root;
	while (true) {
		if (key <= ptr->key) {
			if (!ptr->left) {
				ptr->left = new Node(key);
				return;
			}
			ptr = ptr->left;
		}
		else if (key > ptr->key) {
			if (!ptr->right) {
				ptr->right = new Node(key);
				return;
			}
			ptr = ptr->right;
		}
		else {
			return;
		}
	}
}