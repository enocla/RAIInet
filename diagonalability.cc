export module diagonalability;

import ids;
import board;
import player;
import ability;
import piece;

// lets one of your links also move diagonally
export class DiagonalAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit DiagonalAbility(PlayerId owner);
};

DiagonalAbility::DiagonalAbility(PlayerId owner) : Ability{owner, "Diagonal"} {}

void DiagonalAbility::apply(Board &board, Player &user, const Target &target) {
  // target must be one of your links on the board
  Piece &link = ownLink(board, target);
  link.addMove(Move{Direction::UpLeft});
  link.addMove(Move{Direction::UpRight});
  link.addMove(Move{Direction::DownLeft});
  link.addMove(Move{Direction::DownRight});
}
