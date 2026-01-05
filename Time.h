#pragma once

#include <string>

using namespace std;

// class time
class Time
{
public:
	Time();
	Time(int hours, int minutes);

	// read from a string
	void read(const string&);
	// return true if this is before the other time
	bool before(const Time&) const;
	bool equal(const Time&) const;
	// return the difference in hours
	double difference(const Time&) const;

private:
	int hours = 0;
	int minutes = 0;
};
