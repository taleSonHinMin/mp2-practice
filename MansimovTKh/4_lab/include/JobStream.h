#ifndef TJOBSTREAM_H
#define TJOBSTREAM_H

#include <iostream>

using namespace std;

class TJobStream {
private:
	double JobIntens;
	int JobId;
public:
	TJobStream(double Intens);
	int GetNewJob();
};



#endif
