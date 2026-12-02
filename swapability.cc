export module swapability;

import ids;
import board;
import player;
import ability;

// swaps one of your links with a random other link on the board
export class SwapAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit SwapAbility(PlayerId owner);
};
