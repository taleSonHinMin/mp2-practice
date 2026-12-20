#ifndef TPROC_H
#define TPROC_H

#include <iostream>
#include <cstdlib>

using namespace std;

class TProc {
private:
	double Rate;
	int JobId;
	bool busy;
public:
	TProc(double rate);

	bool TryFinishJob();

	bool IsProcBusy() const;

	void RunNewJob(int JobId);
};


#endif