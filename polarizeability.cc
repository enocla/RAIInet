export module polarizeability;

import ids;
import board;
import player;
import ability;

// turns any link from data to virus or virus to data
export class PolarizeAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit PolarizeAbility(PlayerId owner);
};
