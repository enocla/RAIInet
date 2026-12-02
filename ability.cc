export module ability;
import <string>;

import ids;
import piece;
import board;
import player;

// each card is its own module, adding one is a new module and a case in
// makeAbility (abilityfactory), nothing else changes
export class Ability {
  bool used = false;
  std::string name;  // name for abilities display
  // what each card actually does, called from use()
  // throws std::invalid_argument, changing nothing, if the target is invalid
  virtual void apply(Board &, Player &user, const Target &) = 0;
  PlayerId owner;

protected:
  // target checks shared by the cards, each throws std::invalid_argument
  // check if link is on board (if it is, return its pieceId)
  static PieceId linkOnBoard(const Board &board, const Target &target);
  // one of the owner's links on the board
  Piece &ownLink(Board &board, const Target &target) const;
  // one of an opponent's links on the board
  Piece &opponentLink(Board &board, const Target &target) const;
  // check if square is in-bounds with no link and no effect (if it is, return
  // its position)
  static Position emptySquareOnBoard(const Board &board, const Target &target);

public:
  explicit Ability(PlayerId owner, std::string name);
  virtual ~Ability() = default;

  // throws std::invalid_argument if the card is already used or apply() fails
  // marks the card used on success
  // we are using NVI
  void use(Board &, Player &user, const Target &);
  bool isUsed() const;
  PlayerId getOwner() const;
  const std::string &getName() const;
};
