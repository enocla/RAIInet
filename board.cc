export module board;

import <vector>;
import <memory>;
import <optional>;
import piece;
import player;
import square;
import squareeffect;
export import target;

export class Board {
public:
  static const int width = 8;
  static const int height = 8;
  // every player's links, each starts in the column of its index
  explicit Board(std::vector<Piece> links);

  bool contains(Position position) const;
  const Square &at(Position position) const;
  std::optional<Position> findPiece(PieceId pieceId) const;
  Piece &getPiece(PieceId pieceId);
  const Piece &getPiece(PieceId pieceId) const; // for displays

  // whose edge a link crosses to reach this off-board position, no value for
  // the sides
  std::optional<PlayerId> edgeOwner(Position offBoard) const;

  void placeEffect(Position position, std::unique_ptr<SquareEffect> effect);
  // the only way a link leaves the board, reveals it to recipient and counts
  // it as their download
  void download(PieceId pieceId, Player &recipient);
  void relocate(PieceId pieceId, Position to);
  // swaps the squares of two links that are both on the board
  void swapPositions(PieceId a, PieceId b);

private:
  // GO TO ROW AND THEN COLUMN
  // i.e. vertical and then horizontal
  std::vector<std::vector<Square>> squares;
  std::vector<Piece> pieces;

  // rows in from the owner's own edge
  const int starting_rows[width] = {0, 0, 0, 1, 1, 0, 0, 0};
  const int server_cols[2] = {3, 4};

  Square &squareAt(Position position);
  void addServers();
  // the board row that is rowsIn rows in from player's own edge
  int fromHomeEdge(PlayerId player, int rowsIn) const;
};
