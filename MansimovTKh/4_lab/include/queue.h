#ifndef QUEUE_H
#define	QUEUE_H

#include <iostream>

using namespace std;

const int MAX_MEM_SIZE = 100;

template <class T>
class Queue {
private:
	int memSize;
	int Hi;
	int Li;
	int DataCount;
	T* pMem;

	int getNextId(int idx)
	{
		return (++idx) % memSize;
	}

public:
	Queue(int size = MAX_MEM_SIZE) : memSize(size), DataCount(0), Hi(-1), Li(0)
	{
		if (size > MAX_MEM_SIZE || size <= 0) throw invalid_argument("Invalid size of a queue");
		this->pMem = new T[this->memSize];
	}
	Queue(Queue<T>&& q) : memSize(q.memSize), DataCount(q.DataCount), Hi(q.Hi), Li(q.Li)
	{
		this->pMem = q.pMem;
		q.pMem = nullptr; q.Hi = -1; q.Li = 0; 
		q.DataCount = 0; q.memSize = 0;
	}
	Queue(const Queue<T>& q) : memSize(q.memSize), Hi(q.Hi), Li(q.Li), DataCount(q.DataCount)
	{
		this->pMem = new T[this->memSize];
		int idx = this->Li;
		while (idx != Hi) {
			pMem[idx] = q.pMem[idx];
			idx = (idx + 1) % memSize;
		}

	}
	~Queue()
	{
		delete[] this->pMem;
	}


	void push(T elem)
	{
		if (isFull()) throw exception("The queue is full to push\n");

		this->Hi = getNextId(this->Hi);
		pMem[this->Hi] = elem;
		this->DataCount++;
	}
	T pop()
	{
		if (isEmpty()) throw exception("The queue is empty to pop\n");

		T temp = pMem[this->Li];
		this->Li = getNextId(this->Li);
		this->DataCount--;
		return temp;
	}

	bool isFull() const
	{
		return (this->DataCount == this->memSize);
	}
	bool isEmpty() const
	{
		return (this->DataCount == 0);
	}
};


#endif