export module linkboost;

import ids;
import board;
import player;
import ability;

// every move of one of your links goes one more square in the same direction
export class LinkBoost : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit LinkBoost(PlayerId owner);
};
