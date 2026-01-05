#include "Time.h"
#include "Utilities.h"
#include "Exception.h"
#include <vector>
#include <iomanip>

Time::Time()
{
}

Time::Time(int hours, int minutes)
{
	this->hours = hours;
	this->minutes = minutes;
}

bool Time::before(const Time& t) const
{
	return (hours < t.hours) || ((hours == t.hours) && (minutes < t.minutes));
}

bool Time::equal(const Time& t) const
{
	return (hours == t.hours) && (minutes == t.minutes);
}

void Time::read(const string& str)
{
	vector<string> strs;
	Utilities::split(str, strs, ':');

	if (strs.size() != 2)
	{
		throw std::invalid_argument("Bad time format");
	}
	Utilities::stringToInt(strs[0], hours);
	Utilities::stringToInt(strs[1], minutes);
}

double Time::difference(const Time& t) const
{
	if (hours == t.hours)
	{
		return minutes - t.minutes;
	}
	return hours - t.hours + (minutes - t.minutes) / 60.0;
}
