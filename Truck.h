#pragma once
#include "Vehicle.h"
#include <vector>
#include <memory>

using namespace std;

class Segment;

// class for a truck
class Truck : public Vehicle
{
public:
	Truck(const string& name, const Point& location, unsigned int boxes);
	void add(shared_ptr<Segment> segment);
	virtual void stop();
	// run a step
	virtual void go(const Model& model);
	// been attacked
	void setAttacked();

private:
	virtual string getClassName() const;
	virtual void printStatusSpecific() const;

	// the segments
	vector<shared_ptr<Segment>> segments;
};
