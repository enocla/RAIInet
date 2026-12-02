module board;
import <memory>;
import <stdexcept>;
import serverport;

void Board::addServers() {
  // top two, middle columns are 3 and 4 since 0-indexed
  at(Position{0, 3}).effect = std::make_unique<ServerPort>(PlayerId{1});
  at(Position{0, 4}).effect = std::make_unique<ServerPort>(PlayerId{1});

  // bottom two server ports
  at(Position{height - 1, 3}).effect =
      std::make_unique<ServerPort>(PlayerId{2});
  at(Position{height - 1, 4}).effect =
      std::make_unique<ServerPort>(PlayerId{2});
}

Board::Board(std::vector<Piece> link1, std::vector<Piece> link2) {
  squares.reserve(height);
  for (int i = 0; i < height; ++i) {
    auto &row = squares.emplace_back();
    row.reserve(width);
    for (int j = 0; j < width; ++j) {
      row.emplace_back();
    }
  }

  pieces.reserve(width * 2);

  addServers();

  for (int i = 0; i < (int)link1.size(); i++) {
    at(Position{starting_heights_p1[i], i}).occupant = link1.at(i).getId();
    pieces.push_back(std::move(link1.at(i)));
  }

  for (int i = 0; i < (int)link2.size(); i++) {
    at(Position{starting_heights_p2[i], i}).occupant = link2.at(i).getId();
    pieces.push_back(std::move(link2.at(i)));
  }
}

bool Board::inBoundsLeftRight(Position &position) const {
  return position.col >= 0 && width > position.col;
}

Square &Board::at(Position position) {
  return squares.at(position.row).at(position.col);
}

const Square &Board::at(Position position) const {
  return squares.at(position.row).at(position.col);
}

std::optional<Position> Board::findPiece(PieceId pieceId) const {
  for (int row = 0; row < (int)squares.size(); row++) {
    for (int col = 0; col < (int)squares.at(row).size(); col++) {
      auto &cell = squares.at(row).at(col);
      if (cell.occupant.has_value() && cell.occupant.value() == pieceId) {
        return Position{row, col};
      }
    }
  }
  return std::nullopt;
}

Piece &Board::getPiece(PieceId pieceId) {
  for (auto &piece : pieces) {
    if (piece.getId() == pieceId) {
      return piece;
    }
  }
  throw std::out_of_range{"invalid piece id"};
}

const Piece &Board::getPiece(PieceId pieceId) const {
  for (const auto &piece : pieces) {
    if (piece.getId() == pieceId) {
      return piece;
    }
  }
  throw std::out_of_range{"invalid piece id"};
}

PieceType Board::removeFromBoard(PieceId pieceId, PlayerId recipient) {
  auto pos = findPiece(pieceId);
  if (!pos.has_value()) {
    throw std::logic_error{"removing a link that isn't on the board"};
  }
  auto &piece = getPiece(pieceId);
  at(pos.value()).occupant.reset();
  piece.revealTo(recipient);
  return piece.getType();
}

void Board::relocate(PieceId pieceId, Position to) {
  auto from = findPiece(pieceId);
  if (!from.has_value() || at(to).occupant.has_value()) {
    throw std::logic_error{
        "relocating to an occupied square or from off the board"};
  }
  at(from.value()).occupant.reset();
  at(to).occupant = pieceId;
}

void Board::swapPositions(PieceId a, PieceId b) {
  auto posA = findPiece(a);
  auto posB = findPiece(b);
  if (!posA.has_value() || !posB.has_value()) {
    throw std::logic_error{"swapping a link that isn't on the board"};
  }
  at(*posA).occupant = b;
  at(*posB).occupant = a;
}
