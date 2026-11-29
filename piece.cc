export module piece;

import <compare>;
import <set>;
import <map>;
export import ids;

export enum class PieceType { Data, Virus };

export enum class Direction { Up, Down, Left, Right };

export class Move {
public:
  int dy;
  int dx;
  auto operator<=>(const Move &) const = default;
  Move(Direction dir);
  Move(int dy, int dx);
};

export class Piece {
  PieceId id;
  PlayerId owner;
  PieceType type;
  int strength;
  std::set<Move> moveset;
  std::map<PlayerId, bool> visibility;

public:
  Piece(PieceId id, PlayerId owner, PieceType type, int strength);
  PieceId getId() const;
  PlayerId getOwner() const;
  PieceType getType() const;
  int getStrength() const;
  const std::set<Move> &getMoveset() const;
  void addMove(Move move);
  void removeMove(Move move);
  void polarize();
  char symbol() const; // piece letter: a-h for player 1 and A-H for player 2
  bool isVisibleTo(PlayerId player) const;
  void revealTo(PlayerId player);
};
