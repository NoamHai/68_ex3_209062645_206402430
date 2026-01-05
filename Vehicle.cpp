#include "Vehicle.h"
#include "Warehouse.h"
#include "Exception.h"

Vehicle::Vehicle(const string& name, const Point& location, unsigned int boxes) :
	WorldObject(name, location, boxes)
{
}

VehicleState Vehicle::getState() const
{
	return state;
}

double Vehicle::getSpeed() const
{
	return speed;
}

void Vehicle::setState(VehicleState state)
{
	this->state = state;
}

void Vehicle::printStatusSpecific() const
{
	// print the status
	switch (state)
	{
	case VehicleState::Stopped:
		cout << "Stopped, ";
		break;
	case VehicleState::Parked:
		cout << "Parked, ";
		break;
	case VehicleState::OffRoad:
		cout << "OffRoad, ";
		break;
	case VehicleState::MovingToLocation:
		cout << "Heading to " << "(" << moveToLocation.x << "," << moveToLocation.y << ")" << ", ";
		break;
	case VehicleState::MovingToWarehouse:
		if (warehouse != nullptr)
		{
			cout << "Heading to " << warehouse->getName() << ", ";
		}
		else
		{
			// should not happen
			cout << "Heading to unknown, ";
		}
		break;
	case VehicleState::MovingToDirection:
		cout << "Heading on course " << direction << " deg, ";
		break;
	default:
		break;
	}
}

void Vehicle::setWarehouse(shared_ptr<Warehouse> warehouse)
{
	this->warehouse = warehouse;
}

shared_ptr<Warehouse> Vehicle::getWarehouse() const
{
	return warehouse;
}

void Vehicle::printSpeed() const
{
	cout << "speed " << speed << "km/h";
}

void Vehicle::setDestination(shared_ptr<Warehouse> warehouse)
{
	state = VehicleState::MovingToWarehouse;
	this->warehouse = warehouse;
}

void Vehicle::setSpeed(double speed)
{
	if (speed < 0)
	{
		throw Exception("ERROR speed cannot be negative.");
	}
	this->speed = speed;
}

void Vehicle::setDirection(double direction)
{
	state = VehicleState::MovingToDirection;
	this->direction = direction;
}

void Vehicle::stop()
{
	state = VehicleState::Stopped;
}

void Vehicle::setMoveTo(const Point& location)
{
	moveToLocation = location;
	state = VehicleState::MovingToLocation;
}

void Vehicle::goToLocation()
{
	double distanceToDestination = getLocation().distanceTo
							(moveToLocation);
	double distancePerHour = getSpeed() / MEASUREMENT_UNIT;
	if (distanceToDestination <= distancePerHour)
	{
		// go to the destination
		distancePerHour -= distanceToDestination;
		setLocation(moveToLocation);
		setState(VehicleState::Stopped);
	}
	else
	{
		// go a part of the way
		Point diffLocation(moveToLocation.x - getLocation().x,
			moveToLocation.y - getLocation().y);
		Cartesian_vector cartesian_vector;
		cartesian_vector.delta_x = diffLocation.x;
		cartesian_vector.delta_y = diffLocation.y;
		Polar_vector polar_vector(cartesian_vector);
		polar_vector.r = distancePerHour;
		Cartesian_vector newLocationDelta(polar_vector);
		Point newLocation(getLocation().x + newLocationDelta.delta_x,
			getLocation().y + newLocationDelta.delta_y);
		setLocation(newLocation);
	}
}

void Vehicle::goToDirection()
{
	double distancePerHour = getSpeed() / MEASUREMENT_UNIT;
	Polar_vector polar_vector;
	polar_vector.theta = to_radians(direction);
	polar_vector.r = distancePerHour;
	Cartesian_vector cartesian_vector(polar_vector);
	Point newLocation(getLocation().x + cartesian_vector.delta_x,
		getLocation().y + cartesian_vector.delta_y);
	setLocation(newLocation);
}
