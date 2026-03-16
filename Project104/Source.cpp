#include <iostream>
#include <string>
using namespace std;

class Light
{
public:
	void on()
	{
		cout << "Light is on" << endl;
	}
	void off()
	{
		cout << "Light is off" << endl;
	}
};
class MusicPlayer
{
public:
	void on(string song)
	{
		cout << "'" << song << "' is on" << endl;
	}
	void off(string song)
	{
		cout << "'" << song << "' is off" << endl;
	}
};
class AirCondition
{
public:
	void on()
	{
		cout << "Air condition is on" << endl;
	}
	void off()
	{
		cout << "Air condition is off" << endl;
	}
};

class ICommand
{
public:
	virtual void smartHomeRemote() = 0;
	virtual void undo() = 0;
};
class LightCommand : public ICommand
{
	Light* light;
public:
	LightCommand(Light* l)
	{
		light = l;
	}
	void smartHomeRemote() override
	{
		light->on();
	}
	void undo() override
	{
		light->off();
	}
};
class MusicPlayerCommand : public ICommand
{
	MusicPlayer* musicPlayer;
public:
	MusicPlayerCommand(MusicPlayer* mp)
	{
		musicPlayer = mp;
	}
	void smartHomeRemote() override
	{
		musicPlayer->on("Lucid by I-DLE");
	}
	void undo() override
	{
		musicPlayer->off("Lucid by I-DLE");
	}
};
class AirConditionCommand : public ICommand
{
	AirCondition* airCondition;
public:
	AirConditionCommand(AirCondition* ac)
	{
		airCondition = ac;
	}
	void smartHomeRemote() override
	{
		airCondition->on();
	}
	void undo() override
	{
		airCondition->off();
	}
};
class Controller
{
	ICommand* command;
public:
	Controller() {}
	void setCommand(ICommand* com)
	{
		command = com;
	}
	void pressButton()
	{
		if (command != nullptr)
			command->smartHomeRemote();
	}
	void pressUndo()
	{
		if (command != nullptr)
			command->undo();
	}

};
void Invoker(ICommand* command, bool Undo)
{
	Controller* controller = new Controller();
	controller->setCommand(command);
	controller->pressButton();
	if (Undo)
		controller->pressUndo();
	delete controller;
}

int main()
{
	Light* light = new Light();
	ICommand* command1 = new LightCommand(light);
	Invoker(command1, true);
	cout << endl;
	delete command1;

	MusicPlayer* music = new MusicPlayer();
	ICommand* command2 = new MusicPlayerCommand(music);
	Invoker(command2, false);
	cout << endl;
	delete command2;

	AirCondition* air = new AirCondition();
	ICommand* command3 = new AirConditionCommand(air);
	Invoker(command3, true);
	delete command3;
	
	delete light;
	delete music;
	delete air;

	return 0;
}