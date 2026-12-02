module ability;
import <stdexcept>;
import <variant>;
import <utility>;
import square;

Ability::Ability(PlayerId owner, std::string name)
    : name{std::move(name)}, owner{owner} {}

void Ability::use(Board &board, Player &user, const Target &target) {
  if (used)
    throw std::invalid_argument{name + " has already been used"};
  apply(board, user, target);
  used = true;
}

bool Ability::isUsed() const { return used; }

PlayerId Ability::getOwner() const { return owner; }

const std::string &Ability::getName() const { return name; }

PieceId Ability::linkOnBoard(const Board &board, const Target &target) {
  if (!std::holds_alternative<PieceId>(target.value))
    throw std::invalid_argument{"target must be a link"};
  PieceId id = std::get<PieceId>(target.value);
  if (!board.findPiece(id)) {
    std::string message = "link ";
    message += id.symbol();
    throw std::invalid_argument{message + " isn't on the board"};
  }
  return id;
}

Piece &Ability::ownLink(Board &board, const Target &target) const {
  Piece &link = board.getPiece(linkOnBoard(board, target));
  if (link.getOwner() != owner)
    throw std::invalid_argument{"target must be your own link"};
  return link;
}

Piece &Ability::opponentLink(Board &board, const Target &target) const {
  Piece &link = board.getPiece(linkOnBoard(board, target));
  if (link.getOwner() == owner)
    throw std::invalid_argument{"target must be an opponent's link"};
  return link;
}

Position Ability::emptySquareOnBoard(const Board &board, const Target &target) {
  if (!std::holds_alternative<Position>(target.value))
    throw std::invalid_argument{"target must be a square"};
  Position pos = std::get<Position>(target.value);
  if (!board.contains(pos))
    throw std::invalid_argument{"that square is off the board"};
  auto &square = board.at(pos);
  if (square.occupant.has_value() || square.effect)
    throw std::invalid_argument{"that square must be empty"};
  return pos;
}
