#include <iostream>
#include "BinarySearchTree.h";

using namespace std;

int main() {
	int mas[] = {13, 8, 5, 1};
	BinarySearchTree bin(mas, 4);
	BinarySearchTree bin2(bin);
	return 0;
}