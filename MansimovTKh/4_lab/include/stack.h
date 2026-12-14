#ifndef STACK_H
#define STACK_H

#include <iostream>

using namespace std;

const int MAX_SIZE = 100000;

template<class T>
class Stack {
protected
	T* pMem;
	int memSize;
	int DataCount;
	int Hi;
public:
	Stack(size_t size) {
		if (size > MAX_SIZE || size == 0) throw invalid_argument("Invalid size of a stack");
		this->memSize = size;
		this->DataCount = 0;
		this->Hi = -1;
		this->pMem = new T[this->memSize];
	}
	Stack(const Stack<T>& stack) : memSize(stack.memSize), Hi(stack.Hi), DataCount(stack.DataCount) {
		this->pMem = new T[this->memSize];
		for (int i = 0; i <= this->memSize; i++) {
			this->pMem[i] = stack.pMem[i];
		}
	}
	Stack(Stack<T>&& stack) : memSize(stack.memSize), Hi(stack.Hi), DataCount(stack.DataCount) {
		this->pMem = stack.pMem;
		stack.pMem = nullptr;
		stack.memSize = 0; stack.Hi = -1;
	}
	~Stack() {
		delete[] this->pMem;
	}

	size_t size() { return this->memSize; }

	const Stack& operator = (const Stack<T>& stack)
	{
		if (this == &stack) return *this;

		if (this->memSize != stack.memSize) {
			this->memSize = stack.memSize;
			delete[] this->pMem;
			this->pMem = new T[this->memSize];
		}
		this->DataCount = stack.DataCount;
		this->Hi = stack.Hi;
		for (int i = 0; i <= memSize; i++) {
			this->pMem[i] = stack.pMem[i];
		}
		
	}

	bool isEmpty() const { return (this->Hi == -1); }
	bool isFull() const { return (this->Hi == this->memSize - 1); }

	T Top() const {
		if (isEmpty()) throw out_of_range("The stack is empty");
		return this->pMem[this->Hi];
	}
	void pop() {
		if (isEmpty()) throw out_of_range("The stack is empty");
		this->Hi--;
	}
	void push(const T& elem) {
		if (isFull()) throw out_of_range("The stack is  full");
		this->pMem[++this->Hi] = elem;
	}

	bool operator == (const Stack<T>& stack) const
	{
		if (this->memSize != stack.memSize || this->Hi != stack.Hi) return false;

		for (int i = 0; i <= this->memSize; i++) {
			if (!(this->pMem[i] == stack.pMem[i])) return false;
		}

		return true;
	}
	bool operator != (const Stack<T>& stack) const {
		return !(*this == stack);
	}

};

#endif