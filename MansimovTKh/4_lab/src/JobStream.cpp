#include "JobStream.h"
#include <cstdlib>

TJobStream::TJobStream(double Intens) : JobIntens(Intens), JobId(0)
{
	if (Intens < 0.0 || Intens > 1.0)
		throw invalid_argument("JobIntens must be in [0, 1]");


}
int TJobStream::GetNewJob()
{
	double r = rand() / static_cast<double>(RAND_MAX);
	
	if (r < this->JobIntens)
	{
		return JobId++;
	}

	return -1;
}