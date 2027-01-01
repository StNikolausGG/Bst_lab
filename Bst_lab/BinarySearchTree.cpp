#include "BinarySearchTree.h"

void BinarySearchTree::DeleteTree(Node* root) {
	if (!root) return;
	if (root->left) DeleteTree(root->left);
	if (root->right) DeleteTree(root->right);
	delete root;
}

BinarySearchTree::Node* BinarySearchTree::CopyTree(Node* root) {
	if (!root) return nullptr;
	Node* newNode = new Node(root->key);
	newNode->left = CopyTree(root->left);
	newNode->right = CopyTree(root->right);
	return newNode;
}

//Конструкторы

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
	CopyTree(x.root);
}

BinarySearchTree::BinarySearchTree(BinarySearchTree&& tree) noexcept {
	root = tree.root;
	tree.root = nullptr;
}

//Деструктор

BinarySearchTree::~BinarySearchTree() {
	DeleteTree(root);
	root = nullptr;
}

//Операторы

BinarySearchTree& BinarySearchTree::operator= (const BinarySearchTree& x) {
	if (this != &x) {
		DeleteTree(root);
		root = nullptr;
		root = CopyTree(x.root);
	}
	return *this;
}

BinarySearchTree& BinarySearchTree::operator= (BinarySearchTree&& x) noexcept {
	if (this != &x) {
		DeleteTree(root);
		root = x.root;
		x.root = nullptr;
	}
	return *this;
}

//Другие методы для работы с BST

BinarySearchTree::Node* BinarySearchTree::FindNode(int key) {
	Node* ptr = root;
	while (ptr != nullptr) {
		if (key == ptr->key) return ptr;
		if (key < ptr->key) {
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
	Node* ptr = root;
	while (true) {
		if (key < ptr->key) {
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

void BinarySearchTree::EraseNode(int key) {
	//Поиск нужного узла и его родителя
	Node* parent = nullptr;
	Node* current = root;
	while (current && current->key != key) {
		parent = current;
		if (key < current->key) {
			current = current->left;
		}
		else {
			current = current->right;
		}
	}
	if (!current) return;

	//У узла нет потомков
	if (!current->left && !current->right) {
		if (!parent) {
			root = nullptr;
		}
		else if (parent->left == current) {
			parent->left = nullptr;
		}
		else {
			parent->right = nullptr;
		}
		delete current;
		current = nullptr;
		return;
	}

	//У узла нет левого потомка
	else if (!current->left) {
		if (!parent) {
			root = current->right;
		}
		else if (parent->left == current) {
			parent->left = current->right; 
		}
		else {
			parent->right = current->right;
		}
		delete current;
		current = nullptr;
		return;
	}

	//У узла нет правого потомка
	else if (!current->right) {
		if (!parent) {
			root = current->left;
		}
		else if (parent->right == current) {
			parent->right = current->left;
		}
		else {
			parent->left = current->left;
		}
		delete current;
		current = nullptr;
		return;
	}

	//Оба потомка есть
	else {
		//Ищем в правом поддереве наименьший элемент
		Node* processParent = current;
		Node* process = processParent->right;

		while (process->left) {
			processParent = process;
			process = process->left;
		}

		//Копируем ключ преемника в узел
		current->key = process->key;

		if (processParent == current) {
			processParent->right = process->right;
		}
		else {
			processParent->left = process->right;
		}

		//Освобождаем память
		delete process;
		process = nullptr;
	}
}