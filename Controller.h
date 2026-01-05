#pragma once

#include <vector>
#include <string>

using namespace std;

class View;
class Model;

/* Controller
This class is responsible for controlling the Model and View according to interactions
with the user.
*/

class Controller
{
public:
	Controller(Model* model, View* view);
	~Controller();

	// creates View object, runs the program by accepting user commands, then destroys View object
	void run();

private:
	// handle all kinds of commands
	void handleSizeCommand(const vector<string>& strs);
	void handleZoomCommand(const vector<string>& strs);
	void handleDestinationCommand(const vector<string>& strs);
	void handleAttackCommand(const vector<string>& strs);
	void handlePanCommand(const vector<string>& strs);
	void handleCourseCommand(const vector<string>& strs);
	void handlePositionCommand(const vector<string>& strs);
	void handleCreateCommand(const vector<string>& strs);

	Model* _model_ptr;
	View* _view_ptr;
};
