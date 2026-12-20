#pragma once

/*-- LLStack.h -------------------------------------------------------------

 This header file defines a (template) Stack data type implemented as a
 linked list.  Because it is a class template, the member function
 definitions are also in this file.
 Basic operations:
 constructor:  Constructs an empty stack
 empty:        Checks if a stack is empty
 size:         Returns the number of elements in the stack
 push:         Modifies a stack by adding a value at the top
 top:          Accesses the top stack value; leaves stack unchanged
 pop:          Modifies stack by removing the value at the top
 clear:        Removes every element from the stack
 display:      Displays all the stack elements
 Note: Execution terminates if memory isn't available for a stack element.
 --------------------------------------------------------------------------*/

#include <stdio.h>
#include <iostream>
using namespace std;

template <typename StackElement>
class LLStack
{
public:
	/***** Function Members *****/
	/***** Constructors *****/
	LLStack();
	/*-----------------------------------------------------------------------
	 Construct a Stack object.
	 Precondition:  None.
	 Postcondition: An empty Stack object has been constructed
	 (myTop is initialized to a null pointer).
	 ------------------------------------------------------------------------*/

	LLStack(const LLStack& original);
	/*-----------------------------------------------------------------------
	 Copy Constructor
	 Precondition:  original is the stack to be copied and is received
	 as a const reference parameter.
	 Postcondition: A copy of original has been constructed.
	 ------------------------------------------------------------------------*/

	/***** Destructor *****/
	~LLStack();
	/*------------------------------------------------------------------------
	 Class destructor

	 Precondition:  None
	 Postcondition: The linked list in the stack has been deallocated.
	 ------------------------------------------------------------------------*/

	 /***** Assignment *****/
	const LLStack& operator= (const LLStack& rightHandSide);
	/*------------------------------------------------------------------------
	 Assignment Operator
	 Precondition:  rightHandSide is the stack to be assigned and is
	 received as a const reference parameter.
	 Postcondition: The current stack becomes a copy of rightHandSide
	 and a const reference to it is returned.
	 ------------------------------------------------------------------------*/

	bool empty() const;
	/*------------------------------------------------------------------------
	 Check if stack is empty.
	 Precondition: None
	 Postcondition: Returns true if stack is empty and false otherwise.
	 -----------------------------------------------------------------------*/

	int size() const;
	/*------------------------------------------------------------------------
	 Number of elements in the stack.
	 Precondition: None
	 Postcondition: Returns the number of values stored in the stack.
	 -----------------------------------------------------------------------*/

	void push(const StackElement& value);
	/*------------------------------------------------------------------------
	 Add a value to a stack.

	 Precondition:  value is to be added to this stack
	 Postcondition: value is added at top of stack provided there is space;
	 otherwise, a stack-full message is displayed and execution is
	 terminated.
	 -----------------------------------------------------------------------*/

	void display(ostream& out) const;
	/*------------------------------------------------------------------------
	 Display values stored in the stack.

	 Precondition:  ostream out is open.
	 Postcondition: Stack's contents, from top down, have been output to out.
	 -----------------------------------------------------------------------*/

	StackElement top() const;
	/*------------------------------------------------------------------------
	 Retrieve value at top of stack (if any).

	 Precondition:  Stack is nonempty
	 Postcondition: Value at top of stack is returned, unless the stack is
	 empty; in that case, an error message is displayed and a "garbage
	 value" is returned.
	 -----------------------------------------------------------------------*/

	void pop();
	/*------------------------------------------------------------------------
	 Remove value at top of stack (if any).

	 Precondition:  Stack is nonempty.
	 Postcondition: Value at top of stack has been removed, unless the stack
	 is empty; in that case, an error message is displayed and
	 execution allowed to proceed.
	 -----------------------------------------------------------------------*/

	void clear();
	/*------------------------------------------------------------------------
	 Empty the stack.

	 Precondition:  None.
	 Postcondition: All nodes have been deallocated; the stack is empty.
	 -----------------------------------------------------------------------*/

private:
	/*** Node class ***/
	class Node
	{
	public:
		StackElement data;
		Node* next;
		//--- Node constructor
		Node(StackElement data, Node* next = 0)
			/*-------------------------------------------------------------------
			 Precondition:  None.
			 Postcondition: A Node has been constructed with value in its data
			 part and its next part set to link (default 0).
			 -------------------------------------------------------------------*/
			: data(data), next(next)
		{}
	};

	typedef Node* NodePointer;

	/***** Data Members *****/
	NodePointer myTop;      // pointer to top of stack
	int mySize;             // number of elements in the stack

}; // end of class declaration


//--- Definition of the constructor
template <typename StackElement>
LLStack<StackElement>::LLStack() : myTop(0), mySize(0)
{}

//--- Definition of the copy constructor
template <typename StackElement>
LLStack<StackElement>::LLStack(const LLStack& original) : myTop(0), mySize(0)
{
	if (!original.empty())
	{
		// Copy the first node
		myTop = new Node(original.myTop->data);
		mySize = 1;

		// Copy the rest of the nodes, keeping the same order
		NodePointer lastPtr = myTop;
		for (NodePointer origPtr = original.myTop->next; origPtr != 0; origPtr = origPtr->next)
		{
			lastPtr->next = new Node(origPtr->data);
			lastPtr = lastPtr->next;
			mySize++;
		}
	}
}

//--- Definition of the destructor
template <typename StackElement>
LLStack<StackElement>::~LLStack()
{
	clear();
}

//--- Definition of the assignment operator
template <typename StackElement>
const LLStack<StackElement>& LLStack<StackElement>::operator= (const LLStack& rightHandSide)
{
	if (this != &rightHandSide)          // check that not st = st
	{
		clear();                         // destroy current linked list
		LLStack<StackElement> temp(rightHandSide);   // copy rightHandSide
		myTop = temp.myTop;              // take over its nodes
		mySize = temp.mySize;
		temp.myTop = 0;                  // so temp's destructor frees nothing
		temp.mySize = 0;
	}
	return *this;
}

//--- Definition of empty()
template <typename StackElement>
bool LLStack<StackElement>::empty() const
{
	return (myTop == 0);
}

//--- Definition of size()
template <typename StackElement>
int LLStack<StackElement>::size() const
{
	return mySize;
}

//--- Definition of push()
template <typename StackElement>
void LLStack<StackElement>::push(const StackElement& value)
{
	myTop = new Node(value, myTop);
	mySize++;
}

//--- Definition of display()
template <typename StackElement>
void LLStack<StackElement>::display(ostream& out) const
{
	for (NodePointer ptr = myTop; ptr != 0; ptr = ptr->next)
		out << ptr->data << endl;
}

//--- Definition of top()
template <typename StackElement>
StackElement LLStack<StackElement>::top() const
{
	if (!empty())
		return myTop->data;
	else
	{
		cerr << "*** Stack is empty -- returning garbage value ***\n";
		return StackElement();           // "garbage value"
	}
}

//--- Definition of pop()
template <typename StackElement>
void LLStack<StackElement>::pop()
{
	if (!empty())
	{
		NodePointer ptr = myTop;
		myTop = myTop->next;
		delete ptr;
		mySize--;
	}
	else
		cerr << "*** Stack is empty -- can't remove a value ***\n";
}

//--- Definition of clear()
template <typename StackElement>
void LLStack<StackElement>::clear()
{
	while (!empty())
		pop();
}
