#pragma once
#include "Vehicle.h"
#include <vector>

using namespace std;

#define STATE_TROOPER_SPEED 90.0

// class for state trooper
class StateTrooper : public Vehicle
{
public:
	StateTrooper(const string& name, const Point& location);
	// run a step
	virtual void go(const Model& model);
	void setWarehouses(const vector<shared_ptr<Warehouse>>& warehouses);
	void setStartWarehouse(shared_ptr<Warehouse> startWarehouse);
	virtual void setDestination(shared_ptr<Warehouse> warehouse);
	virtual void stop();

private:
	static bool compareStateTrooper(shared_ptr<Warehouse> w1, shared_ptr<Warehouse> w2);
	virtual string getClassName() const;
	virtual void printStatusSpecific() const;
	// select the next warehouse
	void selectDestinationWarehouse();
	static Point currentStateTrooperLocation;
	// the list of warehouses
	vector<shared_ptr<Warehouse>> warehouses;
	// the warehouse that the state trooper begin from
	shared_ptr<Warehouse> startWarehouse;
};
