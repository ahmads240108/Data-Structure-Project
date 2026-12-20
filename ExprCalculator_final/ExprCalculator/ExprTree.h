#pragma once

/*-- ExprTree.h ------------------------------------------------------------

 This header file defines an expression Binary Tree data type
 (leaves are numbers, internal nodes are operators).
 Basic operations:
 constructor:      Constructs an empty tree
 buildFromPostfix: Builds the tree from a postfix token list (uses a stack)
 empty:            Checks if the tree is empty
 preorder:         Returns the tokens in preorder  (NLR) -> prefix
 inorder:          Returns the tokens in inorder   (LNR)
 postorder:        Returns the tokens in postorder (LRN) -> postfix
 toInfix:          Returns the expression as an infix string
 evaluate:         Computes the value of the expression
 height:           Returns the height of the tree
 Note: The member function definitions are in ExprTree.cpp.
 --------------------------------------------------------------------------*/

#include <string>
#include <vector>
using namespace std;

/*** Node of the binary tree ***/
struct TreeNode
{
	string value;
	TreeNode* left;
	TreeNode* right;

	//--- TreeNode constructor
	TreeNode(const string& value, TreeNode* left = 0, TreeNode* right = 0)
		/*-------------------------------------------------------------------
		 Precondition:  None.
		 Postcondition: A TreeNode has been constructed with value in its
		 value part and its left and right parts set to the given links
		 (default 0).
		 -------------------------------------------------------------------*/
		: value(value), left(left), right(right)
	{}
};

class ExprTree
{
public:
	/***** Function Members *****/
	/***** Constructors *****/
	ExprTree();
	/*-----------------------------------------------------------------------
	 Construct an ExprTree object.
	 Precondition:  None.
	 Postcondition: An empty tree has been constructed
	 (myRoot is initialized to a null pointer).
	 ------------------------------------------------------------------------*/

	ExprTree(const ExprTree& original);
	/*-----------------------------------------------------------------------
	 Copy Constructor
	 Precondition:  original is the tree to be copied and is received
	 as a const reference parameter.
	 Postcondition: A deep copy of original has been constructed.
	 ------------------------------------------------------------------------*/

	/***** Destructor *****/
	~ExprTree();
	/*------------------------------------------------------------------------
	 Class destructor

	 Precondition:  None
	 Postcondition: All the nodes of the tree have been deallocated.
	 ------------------------------------------------------------------------*/

	/***** Assignment *****/
	const ExprTree& operator= (const ExprTree& rightHandSide);
	/*------------------------------------------------------------------------
	 Assignment Operator
	 Precondition:  rightHandSide is the tree to be assigned and is
	 received as a const reference parameter.
	 Postcondition: The current tree becomes a copy of rightHandSide
	 and a const reference to it is returned.
	 ------------------------------------------------------------------------*/

	void clear();
	/*------------------------------------------------------------------------
	 Empty the tree.
	 Precondition:  None.
	 Postcondition: All nodes have been deallocated; the tree is empty.
	 ------------------------------------------------------------------------*/

	void buildFromPostfix(const vector<string>& postfix);
	/*------------------------------------------------------------------------
	 Build the tree from a postfix token list (uses LLStack<TreeNode*>).
	 Precondition:  postfix is a valid postfix expression.
	 Postcondition: The tree holds the expression; if postfix is malformed,
	 an invalid_argument exception is thrown and the tree is left empty.
	 ------------------------------------------------------------------------*/

	bool empty() const;
	/*------------------------------------------------------------------------
	 Check if tree is empty.
	 Precondition:  None.
	 Postcondition: Returns true if the tree is empty and false otherwise.
	 ------------------------------------------------------------------------*/

	const TreeNode* root() const;
	/*------------------------------------------------------------------------
	 Access the root of the tree.
	 Precondition:  None.
	 Postcondition: Returns a pointer to the root (0 if the tree is empty).
	 ------------------------------------------------------------------------*/

	string toInfix() const;
	/*------------------------------------------------------------------------
	 Precondition:  None.
	 Postcondition: Returns the expression, fully parenthesized except for
	 the outermost level, e.g.  3 + (4 * 2)
	 ------------------------------------------------------------------------*/

	vector<string> preorder() const;     // prefix
	vector<string> inorder() const;
	vector<string> postorder() const;    // postfix
	/*------------------------------------------------------------------------
	 Traversals.
	 Precondition:  None.
	 Postcondition: Returns the node values in Node-Left-Right (preorder),
	 Left-Node-Right (inorder) or Left-Right-Node (postorder) order.
	 ------------------------------------------------------------------------*/

	double evaluate() const;
	/*------------------------------------------------------------------------
	 Precondition:  Tree is nonempty.
	 Postcondition: Returns the value of the expression; throws logic_error
	 if the tree is empty and runtime_error on a math error.
	 ------------------------------------------------------------------------*/

	int height() const;
	/*------------------------------------------------------------------------
	 Precondition:  None.
	 Postcondition: Returns the height of the tree (0 for an empty tree).
	 ------------------------------------------------------------------------*/

private:
	/***** Private helper functions (recursive) *****/
	void destroy(TreeNode* subRoot);
	TreeNode* copyTree(const TreeNode* subRoot);
	void preorderAux(const TreeNode* subRoot, vector<string>& out) const;
	void inorderAux(const TreeNode* subRoot, vector<string>& out) const;
	void postorderAux(const TreeNode* subRoot, vector<string>& out) const;
	string infixAux(const TreeNode* subRoot) const;
	double evaluateAux(const TreeNode* subRoot) const;
	int heightAux(const TreeNode* subRoot) const;

	/***** Data Members *****/
	TreeNode* myRoot;       // pointer to the root of the tree

}; // end of class declaration
