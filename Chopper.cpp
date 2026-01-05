#include "Chopper.h"
#include "Exception.h"
#include "Truck.h"
#include "Model.h"

Chopper::Chopper(const string& name, const Point& location) :
	Vehicle(name, location, 0)
{
}

string Chopper::getClassName() const
{
	static string className = "Chopper";
	return className;
}

void Chopper::printStatusSpecific() const
{
	Vehicle::printStatusSpecific();
	printSpeed();
}

void Chopper::attack(shared_ptr<Truck> truck)
{
	truckToAttack = truck;
}

void Chopper::setSpeed(double speed)
{
	if (speed > CHOPPER_MAX_SPEED)
	{
		// make sure that the speed is in the range
		throw Exception("ERROR bad speed for Chopper.");
	}
	Vehicle::setSpeed(speed);
}

void Chopper::increaseAttackRange()
{
	attackRange += GAIN_ATTACK_RANGE;
	if (attackRange > MAX_ATTACK_RANGE)
	{
		attackRange = MAX_ATTACK_RANGE;
	}
}

void Chopper::performAttack(const Model& model)
{
	if (getLocation().distanceTo(truckToAttack->getLocation()) <= attackRange)
	{
		if (!model.hasStateTrooperInRange(truckToAttack->getLocation(), DISTANCE_FROM_TRUCK_TO_STATE_TROOPER))
		{
			truckToAttack->setAttacked();
			increaseAttackRange();
		}
	}
	// attack only in one step
	setState(VehicleState::Stopped);
	truckToAttack = nullptr;
}

void Chopper::go(const Model& model)
{
	if (truckToAttack != nullptr)
	{
		performAttack(model);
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
