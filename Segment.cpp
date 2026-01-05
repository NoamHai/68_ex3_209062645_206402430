#include "Segment.h"

Segment::Segment(const string& warehouseName, const Time& ariveTime, const Time& leaveTime, unsigned int boxes) :
	_warehouseName(warehouseName), _ariveTime(ariveTime), _leaveTime(leaveTime), _boxes(boxes)
{
}

Segment::Segment(const string& warehouseName, const Time& leaveTime) :
	_warehouseName(warehouseName), _leaveTime(leaveTime)
{
}

const Time& Segment::getAriveTime() const
{
	return _ariveTime;
}

const Time& Segment::getLeaveTime() const
{
	return _leaveTime;
}

const string Segment::getWarehouseName() const
{
	return _warehouseName;
}

unsigned int Segment::getBoxes() const
{
	return _boxes;
}
