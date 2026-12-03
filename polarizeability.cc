export module polarizeability;

import ids;
import board;
import player;
import ability;
import piece;

// turns any link from data to virus or virus to data
export class PolarizeAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit PolarizeAbility(PlayerId owner);
};

PolarizeAbility::PolarizeAbility(PlayerId owner) : Ability{owner, "Polarize"} {}

void PolarizeAbility::apply(Board &board, Player &user, const Target &target) {
  board.getPiece(linkOnBoard(board, target))
      .polarize(); // don't need ownership check (can polarize any link)
}
