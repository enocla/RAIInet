export module blockadeability;

import <memory>;
import ids;
import board;
import player;
import ability;
import piece;
import blockade;

// places a blockade no link can enter on an empty square
export class BlockadeAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit BlockadeAbility(PlayerId owner);
};

BlockadeAbility::BlockadeAbility(PlayerId owner) : Ability{owner, "Blockade"} {}

void BlockadeAbility::apply(Board &board, Player &user, const Target &target) {
  board.placeEffect(emptySquareOnBoard(board, target),
                    std::make_unique<Blockade>());
}
