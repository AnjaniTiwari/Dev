#include <iostream.h>
struct Node {
	int data;
	Node* left;
	Node* right;
	int height;
};

class AVL {
	Node* root;
	Node* createNode(int data);
	void setHeight(Node*& tmp);
	void balance(Node*& tmp, int data, bool flag);
	void delBalance(Node*& tmp);
	void insertAVL(Node*& root, int data);
	void preOrder(Node* tmp);
	void inOrder(Node* tmp);
	void postOrder(Node* tmp);
	Node* deleteAVLNode(Node*& root, int data);
	void setMaxNode(Node** tmp, int& rootData);
	void recCopy(Node** root, Node** cpyRoot);
	void LRotation(Node*& root);
	void RRotation(Node*& root);
	int maxHeight(Node* tmp);
	public:
		AVL();
		AVL(AVL& obj);
		AVL& operator=(AVL& obj);
		~AVL();
		void insert(int data);
		void traversal();
		void deleteNode(int data);
		Node* search(int data);
};

AVL::AVL() {
	root = NULL;
}

void AVL::recCopy(Node** root, Node** cpyRoot) {
	if(*cpyRoot) {
		if(!*root) {
			*root = createNode((*cpyRoot)->data);
			if(*root) {
				recCopy(&(*root)->left, &(*cpyRoot)->left);
				recCopy(&(*root)->right, &(*cpyRoot)->right);
            }
		}
	}
}

AVL::AVL(AVL& obj) {
    root = NULL;
	if(obj.root)
		recCopy(&root, &obj.root);
}

AVL& AVL::operator=(AVL& obj) {
	if(obj.root) {
		if(this != &obj) {
        	while(root)
				deleteNode(root->data);
			recCopy(&root, &obj.root);
		}
	}
	return *this;
}

AVL::~AVL() {
	while(root)
		deleteNode(root->data);
}

Node* AVL::createNode(int data) {
	Node* tmp = new Node;
	if(!tmp)
		std::cout << "Memory allocation failed." << std::endl;
	else {
		tmp->data = data;
		tmp->left = tmp->right = NULL;
		tmp->height = 0;
	}
	return tmp;
}

void AVL::LRotation(Node*& root) {
	Node* tmp = root->right;
	root->right = tmp->left;
	root->height = maxHeight(root)+1;
	tmp->left = root;
    tmp->height = maxHeight(tmp)+1;
	root = tmp;
}

void AVL::RRotation(Node*& root) {
	Node* tmp = root->left;
	root->left = tmp->right;
	root->height = maxHeight(root)+1;
	tmp->right = root;
	tmp->height = maxHeight(tmp)+1;
	root = tmp;
}

int AVL::maxHeight(Node* tmp) {
	int h1 = tmp->left != NULL ? tmp->left->height : -1;
	int h2 = tmp->right != NULL ? tmp->right->height : -1;
	return h1 > h2 ? h1 : h2;
}

void AVL::balance(Node*& tmp, int data, bool flag = false) {
	if(!tmp->left && !tmp->right)
    	tmp->height = 0;
	else if(!flag) {
		//left insert
		if(!tmp->right && tmp->left->height+1 < 2)
			tmp->height = tmp->left->height+1;
		else if(tmp->right && tmp->left->height-tmp->right->height >= -1 && tmp->left->height-tmp->right->height <= 1)
			tmp->height = tmp->left->height > tmp->right->height ? tmp->left->height+1 : tmp->right->height+1;
		else {
			if(data > tmp->left->data) {
				Node* tmp2 = tmp->left->right;
				tmp->left->right = tmp2->left;
				tmp2->left = tmp->left;
				tmp2->left->height = maxHeight(tmp2->left)+1;
				tmp->left = tmp2;
				tmp2->height = maxHeight(tmp2)+1;;
			}
			RRotation(tmp);
		}
	}
	else {
		//right insert
		if(!tmp->left && tmp->right->height+1 < 2)
			tmp->height = tmp->right->height+1;
		else if(tmp->left && tmp->left->height-tmp->right->height >= -1 && tmp->left->height-tmp->right->height <= 1)
			tmp->height = tmp->left->height > tmp->right->height ? tmp->left->height+1 : tmp->right->height+1;
		else {
			if(data < tmp->right->data) {
				Node* tmp2 = tmp->right->left;
				tmp->right->left = tmp2->right;
				tmp2->right = tmp->right;
				tmp2->right->height = maxHeight(tmp2->right)+1;
				tmp->right = tmp2;
				tmp->right->height = maxHeight(tmp->right)+1;
			}
			LRotation(tmp);
		}
    }
}

//using recursion
void AVL::insertAVL(Node*& tmp, int data) {
	if(!tmp)
		tmp = createNode(data);
	else if(data < tmp->data) {
		insertAVL(tmp->left, data);
		balance(tmp, data);
	}
	else if(data > tmp->data){
		insertAVL(tmp->right, data);
		balance(tmp, data, true);
	}
	else {
		std::cout << data << " is duplicate data." << std::endl;
	}
}

void AVL::insert(int data) {
	insertAVL(root, data);
}

void AVL::preOrder(Node* tmp) {
    if(tmp) {
		std::cout << tmp->data << " ";
		preOrder(tmp->left);
		preOrder(tmp->right);
    }
}

void AVL::inOrder(Node* tmp) {
	if(tmp) {
		inOrder(tmp->left);
		std::cout << tmp->data << " ";
		inOrder(tmp->right);
	}
}

void AVL::postOrder(Node* tmp) {
	if(tmp) {
		postOrder(tmp->left);
		postOrder(tmp->right);
		std::cout << tmp->data << " ";
	}
}

void AVL::traversal() {
	std::cout << "Pre-order traversal: ";
	preOrder(root);
	std::cout << std::endl << "In-order traversal: ";
	inOrder(root);
	std::cout << std::endl << "Post-order traversal: ";
	postOrder(root);
}

void AVL::setMaxNode(Node** tmp, int& rootData) {
	if((*tmp)->right != NULL && (*tmp)->right->right != NULL) {
		setMaxNode(&(*tmp)->right, rootData);
		delBalance(*tmp);
	}
	else {
		rootData = (*tmp)->right->data;
		Node* tmp2 = (*tmp)->right;
		(*tmp)->right = tmp2->left;
		delete tmp2;
    }
}

void AVL::delBalance(Node*& root) {
	if(root) {
		if(!root->left && !root->right)
			root->height = 0;
		else if(root->left && !root->right) {
			if(root->height > 1) {
                if(!root->left->left) {
                	Node* tmp2 = root->left->right;
					root->left->right = tmp2->left;
					tmp2->left = root->left;
					tmp2->left->height = maxHeight(tmp2->left)+1;
					root->left = tmp2;
					tmp2->height = maxHeight(tmp2)+1;;
                }
				RRotation(root);
			}
		}
		else if(root->right && !root->left) {
			if(root->height > 1) {
				if(!root->right->right) {
					Node* tmp2 = root->right->left;
					root->right->left = tmp2->right;
					tmp2->right = root->right;
					tmp2->right->height = maxHeight(tmp2->right)+1;
					root->right = tmp2;
					root->right->height = maxHeight(root->right)+1;
				}
				LRotation(root);
			}
		}
		else {
			if(root->left->height-root->right->height >= -1 && root->left->height-root->right->height <= 1) {
            	root->height = maxHeight(root)+1;
			}
			else {
				if(root->left->height > root->right->height)
					RRotation(root);
				else
					LRotation(root);
			}
		}
	}
}

Node* AVL::deleteAVLNode(Node*& root, int data) {
	if(!root) {
		std::cout << data << " is not the tree." << std::endl;
    	return root;
	}
	if(data < root->data) {
		deleteAVLNode(root->left, data);
		delBalance(root);
	}
	else if(data > root->data) {
		deleteAVLNode(root->right, data);
		delBalance(root);
	}
	else {
		if(root->left == NULL && root->right == NULL) {
			delete root;
			root = NULL;
		}
		else if(root->left) {
			Node* tmp = root->left;
			if(!tmp->left && !tmp->right) {
				tmp->right = root->right;
				delete root;
				tmp->height = maxHeight(tmp)+1;
				root = tmp;
			}
			else if(!tmp->right) {
				tmp->right = root->right;
				delete root;
				tmp->height = maxHeight(tmp)+1;
				root = tmp;
			}
			else {
				setMaxNode(&tmp, root->data);
				tmp->height = maxHeight(tmp)+1;
            }
		}
		else {
			Node* tmp = root->right;
			delete root;
			tmp->height = maxHeight(tmp)+1;
			root = tmp;
		}
		delBalance(root);
	}
	return root;
}

void AVL::deleteNode(int data) {
	deleteAVLNode(root, data);
}

Node* AVL::search(int data) {
	Node* tmp = root;
	while(tmp) {
		if(data == tmp->data)
			break;
		else if(data < tmp->data)
			tmp = tmp->left;
		else
			tmp = tmp->right;
	}
	if(!tmp)
		std::cout << data << " not in the tree." << std::endl;
	return tmp;
}


int main() {
	AVL obj;
	obj.insert(1);
	obj.insert(2);
	obj.insert(3);
	obj.insert(4);
	obj.insert(5);
	obj.insert(6);
	obj.insert(7);
	obj.insert(8);
	obj.insert(9);
	obj.insert(10);
	obj.insert(11);
	obj.insert(12);
	obj.insert(13);
	obj.insert(14);

	obj.deleteNode(13);
	obj.deleteNode(14);
	obj.deleteNode(12);
	obj.deleteNode(10);
	obj.deleteNode(9);
	obj.deleteNode(8);
	obj.deleteNode(11);
	obj.deleteNode(5);
	obj.deleteNode(6);
	obj.deleteNode(7);
	obj.deleteNode(4);
	obj.deleteNode(1);
	obj.deleteNode(2);
	obj.deleteNode(3);
//	obj.traversal();
	AVL obj2;
	obj2 = obj;
    obj = obj2;
	getchar();
	return 0;
}


