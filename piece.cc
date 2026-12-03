export module piece;

import <compare>;
import <set>;
import <optional>;
export import ids;

export enum class PieceType { Data, Virus };

export enum class Direction {
  Up,
  Down,
  Left,
  Right,
  UpLeft,
  UpRight,
  DownLeft,
  DownRight
};

export class Move {
public:
  int dy;
  int dx;
  auto operator<=>(const Move &) const = default;
  Move(Direction dir);
  Move(int dy, int dx);
  // same direction but only one square, e.g. (-2, 0) -> (-1, 0)
  Move unit() const;
};

export class Piece {
  PieceId id;
  PlayerId owner;
  PieceType type;
  int strength;
  std::set<Move> moveset;
  std::set<PlayerId> visibleTo; // starts with just the owner

public:
  Piece(PieceId id, PlayerId owner, PieceType type, int strength);
  ~Piece();
  PieceId getId() const;
  PlayerId getOwner() const;
  PieceType getType() const;
  int getStrength() const;
  const std::set<Move> &getMoveset() const;
  std::optional<Move> moveFor(Direction dir) const;
  void addMove(Move move);
  void removeMove(Move move);
  void polarize();
  char symbol() const; // piece letter: a-h for player 1 and A-H for player 2
  bool isVisibleTo(PlayerId player) const;
  void revealTo(PlayerId player);
};
