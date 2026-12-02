export module commandinterpreter;

import <iostream>;
import <sstream>;
import <string>;
import <map>;
import <functional>;
import game;

export class CommandInterpreter {
  Game &game;
  bool quit = false;

  // command name -> what it does, each one reads its own arguments from the
  // rest of the line, so a new command or name is one entry in setUpCommands()
  std::map<std::string, std::function<void(std::istringstream &)>> commands;
  void setUpCommands();

public:
  explicit CommandInterpreter(Game &game);

  // reads commands until quit, end of input, or the game ending
  void run(std::istream &in);
};
