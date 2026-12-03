export module commandinterpreter;

import <iostream>;
import <sstream>;
import <string>;
import <map>;
import game;

export class CommandInterpreter {
  Game &game;
  bool quit = false;

  // command name -> what it does, each one reads its arguments
  std::map<std::string, void (CommandInterpreter::*)(std::istringstream &)>
      commands;
  void setUpCommands();

  void move(std::istringstream &iss);
  void abilities(std::istringstream &iss);
  void ability(std::istringstream &iss);
  void board(std::istringstream &iss);
  void sequence(std::istringstream &iss);
  void quitCommand(std::istringstream &iss);

public:
  explicit CommandInterpreter(Game &game);

  // reads commands until quit, end of input, or the game ending
  void run(std::istream &in);
};
