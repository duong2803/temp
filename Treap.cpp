mt19937_64 rng(chrono::high_resolution_clock::now().time_since_epoch().count());

long long Rand(long long l, long long h) {
	return uniform_int_distribution<long long>(l, h)(rng);
}
const int inf = 1e9;

struct Node{
	int x;
	int sum = 0;
	int pri = rng();
	int size = 1;
	Node *left = nullptr, *right = nullptr;
	bool rev = false;
	int lazy = inf;

	Node(int x) : x(x), sum(x) {}
};

inline int get_size(const Node* root){
	return root ? root->size : 0;	
}

inline int get_sum(const Node* root){
	return root ? root->sum : 0;	
}

void push(Node*& root){
	if(root->rev){
		root->rev ^= 1;
		swap(root->left, root->right);
		if(root->left) root->left->rev ^= 1;
		if(root->right) root->right->rev ^= 1;
	}
	
	if(root->lazy != inf){
		root->x = root->lazy;
		root->sum = root->size * root->lazy;
		if(root->left) root->left->lazy = root->lazy;
		if(root->right) root->right->lazy = root->lazy;		

		root->lazy = inf;
	}

}

void pull(Node*& root){
	if(root->left) push(root->left);
	if(root->right) push(root->right);
	root->size = 1 + get_size(root->left) + get_size(root->right);
	root->sum = root->x + get_sum(root->left) + get_sum(root->right);
}

void split(Node *root, Node *&left, Node *&right, int val){
	if(!root){
		left = right = nullptr;
		return;
	}	

	push(root);
	int size = get_size(root->left) + 1;
	if(size <= val)
		split(root->right, root->right, right, val - size), left = root;
	else
		split(root->left, left, root->left, val), right = root;
	pull(root);
}

void merge(Node*& root, Node *left, Node *right){
	if(left) push(left);
	if(right) push(right);
	if(!left || !right){
		root = left ? left : right;
		return;
	}

	if(left->pri > right->pri)
		merge(left->right, left->right, right), root = left;
	else
		merge(right->left, left, right->left), root = right;
	pull(root);
}
