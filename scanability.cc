export module scanability;

import ids;
import board;
import player;
import ability;

// reveals one of the opponent's links to you
export class ScanAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit ScanAbility(PlayerId owner);
};
