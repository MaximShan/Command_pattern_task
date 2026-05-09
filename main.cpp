#include <iostream> 
#include <vector> 
#include <fstream>
using namespace std;




//----------------------------------------------------

class LogCommand {
public:
	virtual ~LogCommand() = default;
	virtual void print(const std::string& message) = 0;
};

class CommandConsole : public LogCommand {

	
public:
	
	void print(const string& message) override {
		cout << message << endl;
	}


};

class CommandFile : public LogCommand {

	std::ofstream file;
public:
	
	void print(const string& message) override {
		file.open("file.txt", ios::trunc);
		file << message << std::endl;
		file.close();
	}
	~CommandFile() {

		if (file.is_open()) {
			file.close();
		}
	}

		

};

class Control {
	vector<LogCommand*> __commands;
public:
	void add_command(LogCommand* cmd) {
		__commands.push_back(cmd);

	}
	void choose_command(int slot, const string& message) {
		__commands[slot]->print(message);
	}
};



int main() {

	Control choose;
	choose.add_command(new CommandConsole());
	choose.add_command(new CommandFile());
	choose.choose_command(0, "Console message ");
	choose.choose_command(1, "File message");

	return 0;
}