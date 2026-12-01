module ability;
import <set>;
import <memory>;
import <algorithm>;
import <stdexcept>;
import <optional>;
import <variant>;
import <random>;
import <utility>;
import piece;
import blockade;
import firewall;

Ability::Ability(PlayerId owner, std::string name) : name{std::move(name)}, owner{owner} {}

bool Ability::use(Board &board, Player &user, const Target &target) {
  if (used || !apply(board, user, target))
    return false;
  used = true;
  return true;
}

bool Ability::isUsed() const { return used; }

const std::string &Ability::getName() const { return name; }

// helper fcn to check if link is on board (if it is, return its pieceId)
std::optional<PieceId> linkOnBoard(const Board &board, const Target &target) {
  if (!std::holds_alternative<PieceId>(target.value))
    return std::nullopt; // not a link but rather a square
  PieceId id = std::get<PieceId>(target.value);
  if (!board.findPiece(id))
    return std::nullopt; // not on board
  return id;
}

// helper fcn to check if square is in-bounds with no link and no effect (if it
// is, return its position)
std::optional<Position> emptySquareOnBoard(Board &board, const Target &target) {
  if (!std::holds_alternative<Position>(target.value))
    return std::nullopt; // not a square but rather a link
  Position pos = std::get<Position>(target.value);
  if (pos.row < 0 || pos.row >= Board::height || pos.col < 0 ||
      pos.col >= Board::width) {
    return std::nullopt; // out of bounds
  }
  auto &square = board.at(pos);
  if (square.occupant.has_value() || square.effect)
    return std::nullopt; // occupied or has effect
  return pos;
}

LinkBoost::LinkBoost(PlayerId owner) : Ability{owner, "Link Boost"} {}

bool LinkBoost::apply(Board &board, Player &user, const Target &target) {
  // target must be a link on the board
  auto id = linkOnBoard(board, target);
  if (!id.has_value())
    return false;
  // target must be owned by you
  if (board.getPiece(*id).getOwner() != user.getId())
    return false;

  // every move goes one more square in the same direction
  Piece &link = board.getPiece(*id);
  auto moves = link.getMoveset();
  for (Move m : moves)
    link.removeMove(m);
  for (Move m : moves)
    link.addMove(Move{m.dy + m.unit().dy, m.dx + m.unit().dx});
  return true;
}

FirewallAbility::FirewallAbility(PlayerId owner) : Ability{owner, "Firewall"} {}

bool FirewallAbility::apply(Board &board, Player &owner, const Target &target) {
  auto pos = emptySquareOnBoard(board, target);
  if (!pos.has_value())
    return false;
  board.at(*pos).effect = std::make_unique<Firewall>(owner.getId());
  return true;
}

DownloadAbility::DownloadAbility(PlayerId owner) : Ability{owner, "Download"} {}

bool DownloadAbility::apply(Board &board, Player &user, const Target &target) {
  // target must be a link on the board
  auto id = linkOnBoard(board, target);
  if (!id.has_value())
    return false;
  // target must be owned by opponent
  if (board.getPiece(*id).getOwner() == user.getId())
    return false;
  // take it off the board and count it as user's download
  user.recordDownload(board.removeFromBoard(*id, user.getId()));
  return true;
}

PolarizeAbility::PolarizeAbility(PlayerId owner) : Ability{owner, "Polarize"} {}

bool PolarizeAbility::apply(Board &board, Player &, const Target &target) {
  auto id = linkOnBoard(board, target);
  if (!id.has_value())
    return false;
  board.getPiece(*id)
      .polarize(); // don't need ownership check (can polarize any link)
  return true;
}

ScanAbility::ScanAbility(PlayerId owner) : Ability{owner, "Scan"} {}

bool ScanAbility::apply(Board &board, Player &user, const Target &target) {
  auto id = linkOnBoard(board, target);
  if (!id.has_value())
    return false;
  // scanning does not reveal player's own links (just reject)
  Piece &piece = board.getPiece(*id);
  if (piece.getOwner() == user.getId())
    return false;
  piece.revealTo(user.getId());
  return true;
}

BlockadeAbility::BlockadeAbility(PlayerId owner) : Ability{owner, "Blockade"} {}

bool BlockadeAbility::apply(Board &board, Player &, const Target &target) {
  auto pos = emptySquareOnBoard(board, target);
  if (!pos.has_value())
    return false;
  board.at(*pos).effect = std::make_unique<Blockade>();
  return true;
}

DiagonalAbility::DiagonalAbility(PlayerId owner) : Ability{owner, "Diagonal"} {}

bool DiagonalAbility::apply(Board &board, Player &user, const Target &target) {
  // target must be one of your links on the board
  auto id = linkOnBoard(board, target);
  if (!id.has_value())
    return false;
  Piece &link = board.getPiece(*id);
  if (link.getOwner() != user.getId())
    return false;
  link.addMove(Move{Direction::UpLeft});
  link.addMove(Move{Direction::UpRight});
  link.addMove(Move{Direction::DownLeft});
  link.addMove(Move{Direction::DownRight});
  return true;
}
SwapAbility::SwapAbility(PlayerId owner) : Ability{owner, "Swap"} {}

// seed from which link is on which square
unsigned boardSeed(const Board &board) {
  unsigned seed = 0;
  for (const auto &row : board.squares)
    for (const auto &square : row)
      seed = seed * 31 + (square.occupant ? square.occupant->value + 1 : 0);
  return seed;
}

bool SwapAbility::apply(Board &board, Player &user, const Target &target) {
  // target must be owned by you
  auto id = linkOnBoard(board, target);
  if (!id.has_value())
    return false;
  if (board.getPiece(*id).getOwner() != user.getId())
    return false;

  std::vector<PieceId> others;
  for (int i = 0; i < 2 * LINKS_PER_PLAYER; ++i)
    if (i != id->value && board.findPiece(PieceId{i}))
      others.push_back(PieceId{i});
  if (others.empty())
    return false;

  std::default_random_engine rng{boardSeed(board)};
  board.swapPositions(*id, others[rng() % others.size()]);
  return true;
}

std::unique_ptr<Ability> makeAbility(char letter, PlayerId owner) {
  switch (letter) {
  case 'L':
    return std::make_unique<LinkBoost>(owner);
  case 'F':
    return std::make_unique<FirewallAbility>(owner);
  case 'D':
    return std::make_unique<DownloadAbility>(owner);
  case 'S':
    return std::make_unique<ScanAbility>(owner);
  case 'P':
    return std::make_unique<PolarizeAbility>(owner);
  case 'B':
    return std::make_unique<BlockadeAbility>(owner);
  case 'A':
    return std::make_unique<DiagonalAbility>(owner);
  case 'E':
    return std::make_unique<SwapAbility>(owner);
  }
  throw std::invalid_argument{std::string{"unknown ability "} + letter};
}

std::vector<std::unique_ptr<Ability>> makeAbilities(const std::string &order,
                                                    PlayerId owner) {
  if (order.size() != 5)
    throw std::invalid_argument{"need exactly 5 abilities"};

  std::vector<std::unique_ptr<Ability>> abilities;
  for (char c : order) {
    if (std::ranges::count(order, c) > 2)
      throw std::invalid_argument{std::string{"at most 2 of "} + c};
    abilities.push_back(makeAbility(c, owner));
  }
  return abilities;
}
