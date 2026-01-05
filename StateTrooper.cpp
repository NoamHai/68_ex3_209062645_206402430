#include "StateTrooper.h"
#include "Model.h"
#include "Warehouse.h"
#include <algorithm>

Point StateTrooper::currentStateTrooperLocation;

StateTrooper::StateTrooper(const string& name, const Point& location) :
	Vehicle(name, location, 0)
{
	setSpeed(STATE_TROOPER_SPEED);
}

string StateTrooper::getClassName() const
{
	static string className = "State_trooper";
	return className;
}

void StateTrooper::printStatusSpecific() const
{
	Vehicle::printStatusSpecific();
	printSpeed();
}

bool StateTrooper::compareStateTrooper(shared_ptr<Warehouse> w1, shared_ptr<Warehouse> w2)
{
	// sort by the distance
	double distanceToW1 = currentStateTrooperLocation.distanceTo(w1->getLocation());
	double distanceToW2 = currentStateTrooperLocation.distanceTo(w2->getLocation());
	if (distanceToW1 < distanceToW2)
	{
		return true;
	}
	if (distanceToW1 > distanceToW2)
	{
		return false;
	}
	// if the distance is equal, sort alphabethically
	return w1->getName() < w2->getName();
}

void StateTrooper::selectDestinationWarehouse()
{
	if (warehouses.size() == 0)
	{
		if (startWarehouse == getWarehouse())
		{
			setWarehouse(nullptr);
			startWarehouse = nullptr;
		}
		else
		{
			setWarehouse(startWarehouse);
		}
		return;
	}
	// select the next warehouse
	currentStateTrooperLocation = getLocation();
	// sort the warehouses and take the first
	std::sort(warehouses.begin(), warehouses.end(), StateTrooper::compareStateTrooper);
	setWarehouse(*warehouses.begin());
	if (warehouses.size() > 0)
	{
		warehouses.erase(warehouses.begin());
	}
	else
	{
		setWarehouse(startWarehouse);
	}
}

void StateTrooper::setDestination(shared_ptr<Warehouse> warehouse)
{
	Vehicle::setDestination(warehouse);
	warehouses.clear();
	startWarehouse = nullptr;
}

void StateTrooper::go(const Model& model)
{
	// run the step according to the state
	if (model.getTime() == 0)
	{
		if (warehouses.size() > 0)
		{
			setState(VehicleState::MovingToWarehouse);
			selectDestinationWarehouse();
		}
	}
	if (getState() == VehicleState::Stopped)
	{
		return;
	}
	if (getState() == VehicleState::MovingToWarehouse)
	{
		double distancePerHour = getSpeed() / MEASUREMENT_UNIT;
		while ((distancePerHour > 0) && (getWarehouse() != nullptr))
		{
			double distanceToDestination = getLocation().distanceTo
							(getWarehouse()->getLocation());
			if (distanceToDestination <= distancePerHour)
			{
				distancePerHour -= distanceToDestination;
				setLocation(getWarehouse()->getLocation());
				selectDestinationWarehouse();
			}
			else
			{
				Point diffLocation(getWarehouse()->getLocation().x - getLocation().x,
					getWarehouse()->getLocation().y - getLocation().y);
				Cartesian_vector cartesian_vector;
				cartesian_vector.delta_x = diffLocation.x;
				cartesian_vector.delta_y = diffLocation.y;
				Polar_vector polar_vector(cartesian_vector);
				polar_vector.r = distancePerHour;
				Cartesian_vector newLocationDelta(polar_vector);
				Point newLocation(getLocation().x + newLocationDelta.delta_x,
						getLocation().y + newLocationDelta.delta_y);
				setLocation(newLocation);
				distancePerHour = 0;
			}
		}
		if (getWarehouse() == nullptr)
		{
			setState(VehicleState::Stopped);
		}
		return;
	}
	if (getState() == VehicleState::MovingToDirection)
	{
		goToDirection();
		return;
	}
	if (getState() == VehicleState::MovingToLocation)
	{
		goToLocation();
		return;
	}
}

void StateTrooper::stop()
{
	Vehicle::stop();
	warehouses.clear();
	setWarehouse(nullptr);
	startWarehouse = nullptr;
}

void StateTrooper::setWarehouses(const vector<shared_ptr<Warehouse>>& warehouses)
{
	this->warehouses = warehouses;
	// remove the warehouse that we are there
	for (auto iter = this->warehouses.begin(); iter != this->warehouses.end(); iter++)
	{
		if ((*iter)->getName() == startWarehouse->getName())
		{
			this->warehouses.erase(iter);
			break;
		}
	}
}

void StateTrooper::setStartWarehouse(shared_ptr<Warehouse> startWarehouse)
{
	this->startWarehouse = startWarehouse;
}
