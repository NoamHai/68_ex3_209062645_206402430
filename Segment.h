#pragma once

#include <string>
#include "Time.h"

using namespace std;

// class for a segment of a truck
class Segment
{
public:
	Segment(const string& warehouseName, const Time& ariveTime, const Time& leaveTime, unsigned int boxes);
	Segment(const string& warehouseName, const Time& leaveTime);
	const Time& getAriveTime() const;
	const Time& getLeaveTime() const;
	const string getWarehouseName() const;
	unsigned int getBoxes() const;

private:
	// the warehouse name
	string _warehouseName;
	// the arival time
	Time _ariveTime;
	// the leave time
	Time _leaveTime;
	// the number of boxes to deliver
	unsigned int _boxes = 0;
};

