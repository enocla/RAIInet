export module blockadeability;

import ids;
import board;
import player;
import ability;

// places a blockade no link can enter on an empty square
export class BlockadeAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit BlockadeAbility(PlayerId owner);
};
