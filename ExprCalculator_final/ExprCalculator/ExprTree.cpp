/*-- ExprTree.cpp ----------------------------------------------------------

 This file implements the ExprTree member functions declared in ExprTree.h.
 --------------------------------------------------------------------------*/

#include "ExprTree.h"
#include "Calculator.h"
#include "LLStack.h"

#include <algorithm>
#include <stdexcept>
using namespace std;

//--- Definition of the constructor
ExprTree::ExprTree() : myRoot(0)
{}

//--- Definition of the copy constructor
ExprTree::ExprTree(const ExprTree& original) : myRoot(0)
{
	myRoot = copyTree(original.myRoot);
}

//--- Definition of the destructor
ExprTree::~ExprTree()
{
	clear();
}

//--- Definition of the assignment operator
const ExprTree& ExprTree::operator= (const ExprTree& rightHandSide)
{
	if (this != &rightHandSide)          // check that not t = t
	{
		TreeNode* newRoot = copyTree(rightHandSide.myRoot);   // copy first (safe)
		clear();                         // destroy the current tree
		myRoot = newRoot;
	}
	return *this;
}

//--- Definition of clear()
void ExprTree::clear()
{
	destroy(myRoot);
	myRoot = 0;
}

//--- Definition of buildFromPostfix()
void ExprTree::buildFromPostfix(const vector<string>& postfix)
{
	clear();
	LLStack<TreeNode*> st;

	try
	{
		for (size_t i = 0; i < postfix.size(); i++)
		{
			const string& tok = postfix[i];

			if (Calculator::isNumber(tok))
			{
				st.push(new TreeNode(tok));
			}
			else if (Calculator::isOperator(tok))
			{
				if (st.size() < 2)
					throw invalid_argument("Not enough operands for operator '" + tok + "'");

				TreeNode* right = st.top();  st.pop();
				TreeNode* left = st.top();   st.pop();
				st.push(new TreeNode(tok, left, right));
			}
			else
			{
				throw invalid_argument("Unknown token '" + tok + "'");
			}
		}

		if (st.size() != 1)
			throw invalid_argument(st.empty() ? "Empty expression"
				: "Too many operands (missing operator)");

		myRoot = st.top();
		st.pop();
	}
	catch (...)
	{
		// free the partially built subtrees still on the stack
		while (!st.empty())
		{
			destroy(st.top());
			st.pop();
		}
		throw;
	}
}

//--- Definition of empty()
bool ExprTree::empty() const
{
	return (myRoot == 0);
}

//--- Definition of root()
const TreeNode* ExprTree::root() const
{
	return myRoot;
}

//--- Definition of toInfix()
string ExprTree::toInfix() const
{
	if (myRoot == 0)
		return "";

	string s = infixAux(myRoot);
	if (myRoot->left)                    // drop the outermost parentheses
		s = s.substr(1, s.size() - 2);
	return s;
}

//--- Definitions of the traversals
vector<string> ExprTree::preorder() const
{
	vector<string> out;
	preorderAux(myRoot, out);
	return out;
}

vector<string> ExprTree::inorder() const
{
	vector<string> out;
	inorderAux(myRoot, out);
	return out;
}

vector<string> ExprTree::postorder() const
{
	vector<string> out;
	postorderAux(myRoot, out);
	return out;
}

//--- Definition of evaluate()
double ExprTree::evaluate() const
{
	if (myRoot == 0)
		throw logic_error("Tree is empty");
	return evaluateAux(myRoot);
}

//--- Definition of height()
int ExprTree::height() const
{
	return heightAux(myRoot);
}

/***** Private helper functions *****/

void ExprTree::destroy(TreeNode* subRoot)
{
	if (subRoot == 0) return;
	destroy(subRoot->left);
	destroy(subRoot->right);
	delete subRoot;
}

TreeNode* ExprTree::copyTree(const TreeNode* subRoot)
{
	if (subRoot == 0) return 0;
	return new TreeNode(subRoot->value, copyTree(subRoot->left), copyTree(subRoot->right));
}

void ExprTree::preorderAux(const TreeNode* subRoot, vector<string>& out) const
{
	if (subRoot == 0) return;
	out.push_back(subRoot->value);               // N
	preorderAux(subRoot->left, out);             // L
	preorderAux(subRoot->right, out);            // R
}

void ExprTree::inorderAux(const TreeNode* subRoot, vector<string>& out) const
{
	if (subRoot == 0) return;
	inorderAux(subRoot->left, out);              // L
	out.push_back(subRoot->value);               // N
	inorderAux(subRoot->right, out);             // R
}

void ExprTree::postorderAux(const TreeNode* subRoot, vector<string>& out) const
{
	if (subRoot == 0) return;
	postorderAux(subRoot->left, out);            // L
	postorderAux(subRoot->right, out);           // R
	out.push_back(subRoot->value);               // N
}

string ExprTree::infixAux(const TreeNode* subRoot) const
{
	if (!subRoot->left && !subRoot->right)
		return subRoot->value;
	return "(" + infixAux(subRoot->left) + " " + subRoot->value + " " + infixAux(subRoot->right) + ")";
}

double ExprTree::evaluateAux(const TreeNode* subRoot) const
{
	if (!subRoot->left && !subRoot->right)
		return stod(subRoot->value);
	return Calculator::applyOp(subRoot->value, evaluateAux(subRoot->left), evaluateAux(subRoot->right));
}

int ExprTree::heightAux(const TreeNode* subRoot) const
{
	if (subRoot == 0) return 0;
	return 1 + max(heightAux(subRoot->left), heightAux(subRoot->right));
}
