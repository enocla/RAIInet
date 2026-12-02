export module diagonalability;

import ids;
import board;
import player;
import ability;

// lets one of your links also move diagonally
export class DiagonalAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit DiagonalAbility(PlayerId owner);
};
