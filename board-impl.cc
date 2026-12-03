module board;
import <memory>;
import <stdexcept>;
import serverport;

// rows are 0-indexed, p1 starts at the top and p2 at the bottom
int Board::fromHomeEdge(PlayerId player, int rowsIn) const {
  return player == PlayerId{1} ? rowsIn : height - 1 - rowsIn;
}

void Board::addServers() {
  // each player's own edge, middle columns are 3 and 4 since 0-indexed
  for (int p = 1; p <= PLAYER_COUNT; ++p)
    for (int col : server_cols)
      squareAt(Position{fromHomeEdge(PlayerId{p}, 0), col}).effect =
          std::make_unique<ServerPort>(PlayerId{p});
}

Board::Board(std::vector<Piece> links) {
  squares.reserve(height);
  for (int i = 0; i < height; ++i) {
    auto &row = squares.emplace_back();
    row.reserve(width);
    for (int j = 0; j < width; ++j) {
      row.emplace_back();
    }
  }

  pieces.reserve(PLAYER_COUNT * LINKS_PER_PLAYER);

  addServers();

  for (auto &link : links) {
    int col = link.getId().index();
    int row = fromHomeEdge(link.getOwner(), starting_rows[col]);
    squareAt(Position{row, col}).occupant = link.getId();
    pieces.push_back(std::move(link));
  }
}

bool Board::contains(Position position) const {
  return position.row >= 0 && position.row < height && position.col >= 0 &&
         position.col < width;
}

Square &Board::squareAt(Position position) {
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

std::optional<PlayerId> Board::edgeOwner(Position offBoard) const {
  if (offBoard.col < 0 || offBoard.col >= width)
    return std::nullopt; // the sides belong to no one
  int edgeRow = offBoard.row < 0 ? 0 : height - 1;
  for (int p = 1; p <= PLAYER_COUNT; ++p) {
    if (fromHomeEdge(PlayerId{p}, 0) == edgeRow)
      return PlayerId{p};
  }
  return std::nullopt;
}

void Board::placeEffect(Position position,
                        std::unique_ptr<SquareEffect> effect) {
  squareAt(position).effect = std::move(effect);
}

void Board::download(PieceId pieceId, Player &recipient) {
  auto pos = findPiece(pieceId);
  if (!pos.has_value()) {
    throw std::logic_error{"downloading a link that isn't on the board"};
  }
  auto &piece = getPiece(pieceId);
  squareAt(pos.value()).occupant.reset();
  piece.revealTo(recipient.getId());
  recipient.recordDownload(piece.getType());
}

void Board::relocate(PieceId pieceId, Position to) {
  auto from = findPiece(pieceId);
  if (!from.has_value() || squareAt(to).occupant.has_value()) {
    throw std::logic_error{
        "relocating to an occupied square or from off the board"};
  }
  squareAt(from.value()).occupant.reset();
  squareAt(to).occupant = pieceId;
}

void Board::swapPositions(PieceId a, PieceId b) {
  auto posA = findPiece(a);
  auto posB = findPiece(b);
  if (!posA.has_value() || !posB.has_value()) {
    throw std::logic_error{"swapping a link that isn't on the board"};
  }
  squareAt(*posA).occupant = b;
  squareAt(*posB).occupant = a;
}
