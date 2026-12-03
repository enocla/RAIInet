module commandinterpreter;
import <fstream>;
import <stdexcept>;
import <optional>;
import piece;
import board;
import observer;

CommandInterpreter::CommandInterpreter(Game &game) : game{game} {
  setUpCommands();
}

void CommandInterpreter::run(std::istream &in) {
  for (std::string line; !quit && !game.isOver() && std::getline(in, line);) {
    try {
      std::istringstream iss{line};
      std::string name;
      if (!(iss >> name))
        throw std::invalid_argument{"missing command"};
      auto command = commands.find(name);
      if (command == commands.end())
        throw std::invalid_argument{"unknown command: " + name};
      (this->*command->second)(iss);
    } catch (std::invalid_argument &e) {
      std::cerr << e.what() << '\n';
    }
  }
}

// read the next whitespace-separated word (or throw if missing)
std::string nextWord(std::istringstream &iss, const std::string &what) {
  std::string word;
  if (!(iss >> word))
    throw std::invalid_argument{"missing " + what};
  return word;
}

// return corresponding pieceId of link (a-h: 0-7, A-H: 8-15) or throw on an
// invalid argument
PieceId linkFromWord(const std::string &word) {
  if (word.size() == 1) {
    if (auto id = PieceId::fromSymbol(word[0]))
      return *id;
  }
  throw std::invalid_argument{"no such link: " + word};
}

// return direction of move or throw on an invalid argument
Direction directionFromWord(const std::string &word) {
  if (word == "up")
    return Direction::Up;
  if (word == "down")
    return Direction::Down;
  if (word == "left")
    return Direction::Left;
  if (word == "right")
    return Direction::Right;
  throw std::invalid_argument{"unknown direction: " + word};
}

// "up right" or "right up"
Direction combine(Direction a, Direction b) {
  bool aVertical = a == Direction::Up || a == Direction::Down;
  bool bVertical = b == Direction::Up || b == Direction::Down;
  if (aVertical == bVertical)
    throw std::invalid_argument{"a diagonal needs up/down and left/right"};
  Direction vertical = aVertical ? a : b;
  Direction horizontal = aVertical ? b : a;
  if (vertical == Direction::Up)
    return horizontal == Direction::Left ? Direction::UpLeft
                                         : Direction::UpRight;
  return horizontal == Direction::Left ? Direction::DownLeft
                                       : Direction::DownRight;
}

int toInt(const std::string &word) {
  std::istringstream num{word};
  int n;
  char leftover;
  if (!(num >> n) || (num >> leftover)) { // throw "x", "3x", etc...
    throw std::invalid_argument{"not a number: " + word};
  }
  return n;
}

// throws anything left on line after a complete command
void rejectExtra(std::istringstream &iss) {
  std::string extra;
  if (iss >> extra)
    throw std::invalid_argument{"unexpected '" + extra + "'"};
}

void CommandInterpreter::setUpCommands() {
  commands["move"] = &CommandInterpreter::move;
  commands["abilities"] = &CommandInterpreter::abilities;
  commands["ability"] = &CommandInterpreter::ability;
  commands["board"] = &CommandInterpreter::board;
  commands["sequence"] = &CommandInterpreter::sequence;
  commands["quit"] = &CommandInterpreter::quitCommand;
}

// move <link> <dir> [<dir>], e.g. "move a up right"
void CommandInterpreter::move(std::istringstream &iss) {
  PieceId piece = linkFromWord(nextWord(iss, "link"));
  Direction direction = directionFromWord(nextWord(iss, "direction"));
  std::string second;
  if (iss >> second)
    direction = combine(direction, directionFromWord(second));
  rejectExtra(iss);
  game.move(piece, direction);
}

void CommandInterpreter::abilities(std::istringstream &iss) {
  rejectExtra(iss);
  game.notifyObservers(Event::ShowAbilities);
}

// ability <N> <link> | ability <N> <row> <col>
void CommandInterpreter::ability(std::istringstream &iss) {
  int abilityId = toInt(nextWord(iss, "ability number"));
  std::string second = nextWord(iss, "target");
  Target target;
  if (second.size() == 1 && !(second[0] >= '0' && second[0] <= '9')) {
    // a link
    target = Target{linkFromWord(second)};
  } else {
    // a square
    int row = toInt(second);
    int col = toInt(nextWord(iss, "column"));
    target = Target{Position{row, col}};
  }
  rejectExtra(iss);
  game.useAbility(abilityId, target);
}

void CommandInterpreter::board(std::istringstream &iss) {
  rejectExtra(iss);
  game.notifyObservers();
}

// sequence <file>
void CommandInterpreter::sequence(std::istringstream &iss) {
  std::string filename = nextWord(iss, "filename");
  rejectExtra(iss);
  std::ifstream file{filename};
  if (!file)
    throw std::invalid_argument{"can't open " + filename};
  run(file);
}

void CommandInterpreter::quitCommand(std::istringstream &iss) {
  rejectExtra(iss);
  quit = true;
}
