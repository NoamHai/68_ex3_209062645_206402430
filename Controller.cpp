#include "Controller.h"
#include "Utilities.h"
#include "Exception.h"
#include "View.h"
#include "Model.h"
#include <string>
#include <vector>
#include <iostream>

using namespace std;

Controller::Controller(Model* model, View* view) :
	_model_ptr(model), _view_ptr(view)
{
}

Controller::~Controller()
{
}

void Controller::run()
{
	string command;
	vector<string> strs;
	// the main loop
	while (true)
	{
		try
		{
			cout << "Time " << _model_ptr->getTime() << ": Enter command: ";
			// get the command from the user
			getline(cin, command);
			Utilities::split(command, strs, ' ');
			if (strs.size() == 0)
			{
				throw Exception("ERROR bad command.");
			}
			// commands without arguments
			if (strs.size() == 1)
			{
				if (strs[0] == "status")
				{
					_model_ptr->status();
				}
				else if (strs[0] == "default")
				{
					_view_ptr->setDefault();
				}
				else if (strs[0] == "go")
				{
					_model_ptr->go();
				}
				else if (strs[0] == "show")
				{
					_view_ptr->show();
				}
				else if (strs[0] == "exit")
				{
					break;
				}
				else
				{
					throw Exception("ERROR bad command.");
				}
			}
			else if (strs.size() == 2)
			{
				if (strs[0] == "size")
				{
					handleSizeCommand(strs);
				}
				else if (strs[0] == "zoom")
				{
					handleZoomCommand(strs);
				}
				else if (strs[1] == "stop")
				{
					_model_ptr->stop(strs);
				}
				else
				{
					throw Exception("ERROR bad command.");
				}
			}
			else if (strs.size() == 3)
			{
				if (strs[1] == "destination")
				{
					handleDestinationCommand(strs);
				}
				else if (strs[1] == "attack")
				{
					handleAttackCommand(strs);
				}
				else if (strs[0] == "pan")
				{
					handlePanCommand(strs);
				}
			}
			if ((strs.size() == 3) || (strs.size() == 4))
			{
				if (strs[1] == "course")
				{
					handleCourseCommand(strs);
				}
			}
			if ((strs.size() >= 3) && (strs.size() <= 5))
			{
				if (strs[1] == "position")
				{
					handlePositionCommand(strs);
				}
				if (strs[0] == "create")
				{
					handleCreateCommand(strs);
				}
			}
		}
		catch (Exception ex)
		{
			cout << ex.getMessage() << endl;
		}
	}
}

void Controller::handleCreateCommand(const vector<string>& strs)
{
	_model_ptr->create(strs);
}

void Controller::handlePositionCommand(const vector<string>& strs)
{
	_model_ptr->position(strs);
}

void Controller::handleCourseCommand(const vector<string>& strs)
{
	_model_ptr->course(strs);
}

void Controller::handlePanCommand(const vector<string>& strs)
{
	double x, y;
	Utilities::stringToDouble(strs[1], x);
	Utilities::stringToDouble(strs[2], y);
	_view_ptr->setPan(x, y);
}

void Controller::handleAttackCommand(const vector<string>& strs)
{
	_model_ptr->attack(strs);
}

void Controller::handleDestinationCommand(const vector<string>& strs)
{
	_model_ptr->destination(strs);
}

void Controller::handleSizeCommand(const vector<string>& strs)
{
	int size;
	Utilities::stringToInt(strs[1], size);
	_view_ptr->setSize(size);
}

void Controller::handleZoomCommand(const vector<string>& strs)
{
	double zoom;
	Utilities::stringToDouble(strs[1], zoom);
	_view_ptr->setZoom(zoom);
}
