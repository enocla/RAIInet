module commandinterpreter;
import <fstream>;
import <stdexcept>;
import <sstream>;
import piece;

CommandInterpreter::CommandInterpreter(Game &game) : game{game} {}

void CommandInterpreter::run(std::istream &in) {
  for (std::string line; !quit && !game.isOver() && std::getline(in, line);) {
    try {
      Command command = parse(line);
      if (command.type == CommandType::Quit) {
        quit = true;
      } else if (command.type == CommandType::Sequence) {
        std::ifstream file{command.filename};
        if (!file)
          throw std::invalid_argument{"can't open " + command.filename};
        run(file);
      } else if (command.type == CommandType::Board) {
        game.notifyObservers();
      } else if (command.type == CommandType::Abilities) {
        game.notifyObservers(Event::ShowAbilities);
      } else if (command.type == CommandType::Move) {
        if (!game.move(command.piece, command.direction))
          throw std::invalid_argument{"illegal move"};
      } else if (command.type == CommandType::Ability) {
        if (!game.useAbility(command.abilityId, command.target))
          throw std::invalid_argument{"can't use that ability"};
      }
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
    char c = word[0];
    if (c >= 'a' && c < 'a' + LINKS_PER_PLAYER)
      return PieceId{c - 'a'};
    if (c >= 'A' && c < 'A' + LINKS_PER_PLAYER)
      return PieceId{LINKS_PER_PLAYER + (c - 'A')};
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

// Word->integer conversion ("3" -> 3)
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

Command CommandInterpreter::parse(std::string line) {
  Command command{};
  std::istringstream iss{line};
  std::string word = nextWord(iss, "command");

  if (word == "move") { // move <link> <dir> [<dir>], e.g. "move a up right"
    command.type = CommandType::Move;
    command.piece = linkFromWord(nextWord(iss, "link"));
    command.direction = directionFromWord(nextWord(iss, "direction"));
    std::string second;
    if (iss >> second)
      command.direction = combine(command.direction, directionFromWord(second));
  } else if (word == "abilities") {
    command.type = CommandType::Abilities;
  } else if (word ==
             "ability") { // ability <N> <link> | ability <N> <row> <col>
    command.type = CommandType::Ability;
    command.abilityId = toInt(nextWord(iss, "ability number"));
    std::string second = nextWord(iss, "target");
    if (second.size() == 1 && !(second[0] >= '0' && second[0] <= '9')) {
      // a link
      command.target = Target{linkFromWord(second)};
    } else {
      // a square
      int row = toInt(second);
      int col = toInt(nextWord(iss, "column"));
      command.target = Target{Position{row, col}};
    }
  } else if (word == "board") {
    command.type = CommandType::Board;
  } else if (word == "sequence") { // sequence <file>
    command.type = CommandType::Sequence;
    command.filename = nextWord(iss, "filename");
  } else if (word == "quit") {
    command.type = CommandType::Quit;
  } else {
    throw std::invalid_argument{"unknown command: " + word};
  }
  rejectExtra(iss);
  return command;
}
