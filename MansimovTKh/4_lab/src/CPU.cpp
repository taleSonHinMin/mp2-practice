#include "CPU.h"

TProc::TProc(double rate) : Rate(rate), JobId(-1), busy(false) {
	if (Rate < 0.0 || Rate > 1.0)
		throw invalid_argument("Processor must be in [0, 1]");
}

bool TProc::IsProcBusy() const
{
	return this->busy;
}

bool TProc::TryFinishJob() {
	if (!this->busy) return; //если ЦП свободен

	double r = rand() / static_cast<double>(RAND_MAX);
	if (r < this->Rate)
	{
		this->busy = false;
		this->JobId = -1;
		return true;
	}
	return false;
}

void TProc::RunNewJob(int id)
{
	if (this->busy) return;

	this->JobId = id;
	this->busy = true;
}