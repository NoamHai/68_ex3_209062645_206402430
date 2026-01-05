#include "Truck.h"
#include "Model.h"
#include "Time.h"
#include "Segment.h"
#include "Warehouse.h"
#include <iostream>

using namespace std;

Truck::Truck(const string& name, const Point& location, unsigned int boxes) :
	Vehicle(name, location, boxes)
{
}

void Truck::add(shared_ptr<Segment> segment)
{
	segments.push_back(segment);
}

string Truck::getClassName() const
{
	static string className = "Truck";
	return className;
}

void Truck::printStatusSpecific() const
{
	Vehicle::printStatusSpecific();
	cout << "Crates: " << getBoxes();
}

void Truck::stop()
{
	Vehicle::stop();
	segments.clear();
}

void Truck::go(const Model& model)
{
	if (getState() == VehicleState::MovingToLocation)
	{
		goToLocation();
		return;
	}
	if (model.getTime() == 0)
	{
		// in the first step, the truck parks in the warehouse
		setState(VehicleState::Parked);
	}
	if (getState() == VehicleState::Parked)
	{
		if (segments.size() > 0)
		{
			shared_ptr<Segment> segment = segments[0];
			Time endOfStep(model.getTime() + STEP_LENGTH, 0);
			if (endOfStep.before(segment->getLeaveTime()))
			{
				// we need to stay in the warehouse
				return;
			}
			segments.erase(segments.begin());
			if (segments.size() == 0)
			{
				// finished the all trip
				setState(VehicleState::Stopped);
				return;
			}
			// here we need to leave
			shared_ptr<Segment> nextSegment = segments[0];
			string warehouseName = nextSegment->getWarehouseName();
			shared_ptr<Warehouse> warehouse = model.getWarehouse(warehouseName);
			setWarehouse(warehouse);
			setState(VehicleState::MovingToWarehouse);
			double timeToConsumeThisStep = endOfStep.difference(segment->getLeaveTime());
			const Point& nextWarehouseLocation = warehouse->getLocation();
			double distanceToNextWarehouseLocation = getLocation().distanceTo(nextWarehouseLocation);
			double timeToTarget = nextSegment->getAriveTime().difference(segment->getLeaveTime());
			double speed = distanceToNextWarehouseLocation / timeToTarget;
			setSpeed(speed);
			speed /= MEASUREMENT_UNIT;
			Point diffLocation(nextWarehouseLocation.x - getLocation().x,
				nextWarehouseLocation.y - getLocation().y);
			Cartesian_vector cartesian_vector;
			cartesian_vector.delta_x = diffLocation.x;
			cartesian_vector.delta_y = diffLocation.y;
			Polar_vector polar_vector(cartesian_vector);
			polar_vector.r = speed * timeToConsumeThisStep;
			Cartesian_vector newLocationDelta(polar_vector);
			Point newLocation(getLocation().x + newLocationDelta.delta_x,
				getLocation().y + newLocationDelta.delta_y);
			setLocation(newLocation);
			setMoveTo(warehouse->getLocation());
			setState(VehicleState::MovingToWarehouse);
			return;
		}
	}
	if (getState() == VehicleState::MovingToWarehouse)
	{
		goToLocation();
		if (getState() == VehicleState::Stopped)
		{
			// if the truck arived the warehouse
			setState(VehicleState::Parked);
			if (segments.size() > 0)
			{
				shared_ptr<Segment> segment = segments[0];
				shared_ptr<Warehouse> warehouse = getWarehouse();
				// move boxes from the truck to the warehouse
				if (warehouse != nullptr)
				{
					warehouse->setBoxes(warehouse->getBoxes() + segment->getBoxes());
				}
				setBoxes(getBoxes() - segment->getBoxes());
				// remove the current segment
				segments.erase(segments.begin());
				if (segments.size() == 0)
				{
					// finished the all trip
					setState(VehicleState::Stopped);
					setWarehouse(nullptr);
					return;
				}
				shared_ptr<Segment> nextSegment = segments[0];
				string warehouseName = nextSegment->getWarehouseName();
				warehouse = model.getWarehouse(warehouseName);
				setWarehouse(warehouse);
				return;
			}
			return;
		}
	}
}

void Truck::setAttacked()
{
	setBoxes(0);
	setState(VehicleState::OffRoad);
	segments.clear();
}
